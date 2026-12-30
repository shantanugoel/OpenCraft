// Serial ports and TCP connections for the devices of OpenCraft that are not HID devices.
// Each stream is a file descriptor in the mode with no block. `poll` gives the time limits.

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>
#include <limits.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>
#include <dirent.h>
#include <strings.h>
#include <termios.h>
#include <netdb.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netinet/tcp.h>

// Results that are not a file descriptor and not a number of bytes.
#define OC_STREAM_ABSENT -1 // Nothing is at the address now.
#define OC_STREAM_BUSY   -2 // The port is there, and this process cannot have it.
#define OC_STREAM_GONE   -3 // The other end closed the stream, or the stream has an error.
#define OC_STREAM_ERR    -4 // Each other error. `err_out` gets the value of `errno`.

#define OC_STREAM_PORT_DIR    "/dev"
#define OC_STREAM_PORT_PREFIX "cu.usbmodem"
#define OC_STREAM_PATH_MAX    1024

static int64_t now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000 + (int64_t)(ts.tv_nsec / 1000000);
}

static int poll_ms(uint64_t ms) {
    return ms > (uint64_t)INT_MAX ? INT_MAX : (int)ms;
}

// Copy `len` bytes of text to `out` and put a zero byte at the end. 0: the text has a zero
// byte in it, or it is too long.
static int to_c_string(const uint8_t *text, size_t len, char *out, size_t cap) {
    if (len == 0 || len >= cap || memchr(text, 0, len) != NULL) return 0;
    memcpy(out, text, len);
    out[len] = '\0';
    return 1;
}

static int has_text_no_case(const char *name, const char *text) {
    size_t n = strlen(text);
    if (n == 0) return 1;
    for (const char *p = name; *p != '\0'; p++) {
        if (strncasecmp(p, text, n) == 0) return 1;
    }
    return 0;
}

// The path of the first serial port that has `text` in its name, in the order of the names. A
// port has the name `cu.usbmodem...`. The comparison ignores upper case and lower case.
// Returns the length of the path in `out`, or 0 if the computer has no such port.
int64_t oc_stream_first_port(const uint8_t *text, size_t text_len, uint8_t *out, size_t out_cap) {
    char want[128];
    if (!to_c_string(text, text_len, want, sizeof(want))) return 0;
    DIR *dir = opendir(OC_STREAM_PORT_DIR);
    if (!dir) return 0;
    char best[NAME_MAX + 1];
    best[0] = '\0';
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        const char *name = entry->d_name;
        if (strncasecmp(name, OC_STREAM_PORT_PREFIX, strlen(OC_STREAM_PORT_PREFIX)) != 0) continue;
        if (!has_text_no_case(name, want)) continue;
        if (best[0] == '\0' || strcmp(name, best) < 0) {
            strlcpy(best, name, sizeof(best));
        }
    }
    closedir(dir);
    if (best[0] == '\0') return 0;
    char path[OC_STREAM_PATH_MAX];
    int n = snprintf(path, sizeof(path), "%s/%s", OC_STREAM_PORT_DIR, best);
    if (n <= 0 || (size_t)n >= sizeof(path) || (size_t)n > out_cap) return 0;
    memcpy(out, path, (size_t)n);
    return n;
}

// Open the serial port at `path` and put it in raw mode. The bytes that the port holds from an
// earlier program are dropped. Returns the file descriptor, or one of the results above.
int64_t oc_stream_open_serial(const uint8_t *path, size_t path_len, int32_t *err_out) {
    if (err_out) *err_out = 0;
    char name[OC_STREAM_PATH_MAX];
    if (!to_c_string(path, path_len, name, sizeof(name))) {
        if (err_out) *err_out = EINVAL;
        return OC_STREAM_ERR;
    }
    // Not the controlling terminal of this process. No wait for a carrier.
    int fd = open(name, O_RDWR | O_NOCTTY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) {
        int e = errno;
        // ENXIO: the device went away, and the name is there for a moment more.
        if (e == ENOENT || e == ENXIO) return OC_STREAM_ABSENT;
        if (e == EBUSY || e == EACCES || e == EPERM) return OC_STREAM_BUSY;
        if (err_out) *err_out = e;
        return OC_STREAM_ERR;
    }
    struct termios settings;
    if (tcgetattr(fd, &settings) != 0) {
        // A file that is not a terminal.
        if (err_out) *err_out = errno;
        close(fd);
        return OC_STREAM_ERR;
    }
    cfmakeraw(&settings);
    // No modem lines, and the receiver on.
    settings.c_cflag |= (tcflag_t)(CLOCAL | CREAD);
    // A read returns at once with the bytes that are there.
    settings.c_cc[VMIN] = 0;
    settings.c_cc[VTIME] = 0;
    cfsetspeed(&settings, B115200);
    if (tcsetattr(fd, TCSANOW, &settings) != 0) {
        if (err_out) *err_out = errno;
        close(fd);
        return OC_STREAM_ERR;
    }
    // No second program on the port. A port that cannot do this operates also without it.
    (void)ioctl(fd, TIOCEXCL);
    (void)tcflush(fd, TCIOFLUSH);
    return fd;
}

// Connect to the TCP port `port` of `host` and wait at most `timeout_ms`. Returns the file
// descriptor, `OC_STREAM_ABSENT` if nothing listens at the address now, or `OC_STREAM_ERR`.
int64_t oc_stream_connect_tcp(const uint8_t *host, size_t host_len, uint16_t port, uint64_t timeout_ms, int32_t *err_out) {
    if (err_out) *err_out = 0;
    char name[256];
    if (!to_c_string(host, host_len, name, sizeof(name))) {
        if (err_out) *err_out = EINVAL;
        return OC_STREAM_ERR;
    }
    char service[8];
    snprintf(service, sizeof(service), "%u", (unsigned)port);
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    struct addrinfo *list = NULL;
    if (getaddrinfo(name, service, &hints, &list) != 0 || list == NULL) {
        return OC_STREAM_ABSENT;
    }
    int64_t deadline = now_ms() + (int64_t)poll_ms(timeout_ms);
    int64_t result = OC_STREAM_ABSENT;
    for (struct addrinfo *ai = list; ai != NULL; ai = ai->ai_next) {
        int fd = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (fd < 0) continue;
        int on = 1;
        // A write to a closed connection is an error, not a signal that stops the process.
        (void)setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &on, sizeof(on));
        (void)fcntl(fd, F_SETFD, FD_CLOEXEC);
        int flags = fcntl(fd, F_GETFL, 0);
        if (flags < 0 || fcntl(fd, F_SETFL, flags | O_NONBLOCK) != 0) {
            close(fd);
            continue;
        }
        int connected = connect(fd, ai->ai_addr, ai->ai_addrlen) == 0;
        if (!connected && errno == EINPROGRESS) {
            int64_t left = deadline - now_ms();
            struct pollfd p = { .fd = fd, .events = POLLOUT, .revents = 0 };
            if (left > 0 && poll(&p, 1, (int)left) > 0) {
                int so_error = 0;
                socklen_t so_len = sizeof(so_error);
                if (getsockopt(fd, SOL_SOCKET, SO_ERROR, &so_error, &so_len) == 0 && so_error == 0) {
                    connected = 1;
                }
            }
        }
        if (!connected) {
            close(fd);
            continue;
        }
        // A report is small, and the device must get it immediately.
        (void)setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &on, sizeof(on));
        result = fd;
        break;
    }
    freeaddrinfo(list);
    return result;
}

// Read at most `cap` bytes and wait at most `timeout_ms` for the first byte. Returns the
// number of bytes, 0 if the time limit expired with no byte, or `OC_STREAM_GONE`.
int64_t oc_stream_read(int64_t fd, uint8_t *buf, size_t cap, uint64_t timeout_ms) {
    if (fd < 0 || cap == 0) return OC_STREAM_GONE;
    struct pollfd p = { .fd = (int)fd, .events = POLLIN, .revents = 0 };
    int ready = poll(&p, 1, poll_ms(timeout_ms));
    if (ready == 0) return 0;
    if (ready < 0) return errno == EINTR ? 0 : OC_STREAM_GONE;
    ssize_t n = read((int)fd, buf, cap);
    if (n > 0) return (int64_t)n;
    // `poll` told that the stream is ready. A read of no byte then means that the other end
    // is gone.
    if (n == 0) return OC_STREAM_GONE;
    if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR) return 0;
    return OC_STREAM_GONE;
}

// Write all of `data`. A stream that takes no byte for `timeout_ms` counts as gone.
// Returns 0, or `OC_STREAM_GONE`.
int32_t oc_stream_write(int64_t fd, const uint8_t *data, size_t len, uint64_t timeout_ms) {
    if (fd < 0) return OC_STREAM_GONE;
    int64_t deadline = now_ms() + (int64_t)poll_ms(timeout_ms);
    while (len > 0) {
        ssize_t n = write((int)fd, data, len);
        if (n > 0) {
            data += n;
            len -= (size_t)n;
            continue;
        }
        if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) {
            int64_t left = deadline - now_ms();
            if (left <= 0) return OC_STREAM_GONE;
            struct pollfd p = { .fd = (int)fd, .events = POLLOUT, .revents = 0 };
            (void)poll(&p, 1, (int)left);
            continue;
        }
        return OC_STREAM_GONE;
    }
    return 0;
}

void oc_stream_close(int64_t fd) {
    if (fd >= 0) close((int)fd);
}

// --- For the tests -----------------------------------------------------------------------

// Make a pseudo-terminal. The device side is a serial port for `oc_stream_open_serial`: its
// path goes to `path_out`, and its length to `len_out`. Returns the file descriptor of the
// program side, in the mode with no block, or a negative value.
int64_t oc_stream_test_pty(uint8_t *path_out, size_t cap, int32_t *len_out) {
    if (len_out) *len_out = 0;
    int fd = posix_openpt(O_RDWR | O_NOCTTY);
    if (fd < 0) return OC_STREAM_ERR;
    if (grantpt(fd) != 0 || unlockpt(fd) != 0) {
        close(fd);
        return OC_STREAM_ERR;
    }
    const char *name = ptsname(fd);
    size_t n = name ? strlen(name) : 0;
    if (n == 0 || n > cap) {
        close(fd);
        return OC_STREAM_ERR;
    }
    memcpy(path_out, name, n);
    if (len_out) *len_out = (int32_t)n;
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags >= 0) (void)fcntl(fd, F_SETFL, flags | O_NONBLOCK);
    return fd;
}

// Listen on a TCP port of the loopback interface that the system selects. The port number
// goes to `port_out`. Returns the file descriptor of the listener, or a negative value.
int64_t oc_stream_test_listen(int32_t *port_out) {
    if (port_out) *port_out = 0;
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return OC_STREAM_ERR;
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = 0;
    socklen_t len = sizeof(addr);
    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) != 0 || listen(fd, 4) != 0 ||
        getsockname(fd, (struct sockaddr *)&addr, &len) != 0) {
        close(fd);
        return OC_STREAM_ERR;
    }
    if (port_out) *port_out = (int32_t)ntohs(addr.sin_port);
    return fd;
}

// Accept one connection on the listener `fd` and wait at most `timeout_ms`. Returns the file
// descriptor of the connection, in the mode with no block, or a negative value.
int64_t oc_stream_test_accept(int64_t fd, uint64_t timeout_ms) {
    struct pollfd p = { .fd = (int)fd, .events = POLLIN, .revents = 0 };
    if (poll(&p, 1, poll_ms(timeout_ms)) <= 0) return OC_STREAM_ABSENT;
    int conn = accept((int)fd, NULL, NULL);
    if (conn < 0) return OC_STREAM_ERR;
    int on = 1;
    (void)setsockopt(conn, SOL_SOCKET, SO_NOSIGPIPE, &on, sizeof(on));
    int flags = fcntl(conn, F_GETFL, 0);
    if (flags >= 0) (void)fcntl(conn, F_SETFL, flags | O_NONBLOCK);
    return conn;
}
