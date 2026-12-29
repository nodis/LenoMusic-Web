/*
 * fnos-bridge — 飞牛 fnOS 适配小工具（静态编译，x86_64）
 *
 * 用法:
 *   fnos-bridge serve <unix_socket_path> <tcp_port>
 *       在 unix_socket_path 监听（供飞牛统一网关转发），把每个连接双向转发到 127.0.0.1:<tcp_port>
 *   fnos-bridge folders <appname> <uid>
 *       通过 /var/run/trim_open_gateway_apiscope.socket 查询应用共享授权目录与用户授权目录，
 *       每行输出一个 JSON 响应体（第一行 shared，第二行 user，查询失败则输出 {"code":-1,...}）
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <poll.h>

static void on_sigchld(int sig) { (void)sig; while (waitpid(-1, NULL, WNOHANG) > 0) {} }

static int tcp_connect(int port) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    struct sockaddr_in a;
    memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET;
    a.sin_port = htons((uint16_t)port);
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (connect(fd, (struct sockaddr *)&a, sizeof(a)) < 0) { close(fd); return -1; }
    return fd;
}

static void relay(int c, int u) {
    struct pollfd p[2];
    p[0].fd = c; p[0].events = POLLIN;
    p[1].fd = u; p[1].events = POLLIN;
    char buf[65536];
    for (;;) {
        int r = poll(p, 2, -1);
        if (r < 0) { if (errno == EINTR) continue; break; }
        for (int i = 0; i < 2; i++) {
            if (!(p[i].revents & (POLLIN | POLLHUP | POLLERR))) continue;
            int from = p[i].fd;
            int to = p[1 - i].fd;
            ssize_t n = recv(from, buf, sizeof(buf), 0);
            if (n <= 0) return;
            ssize_t off = 0;
            while (off < n) {
                ssize_t w = send(to, buf + off, (size_t)(n - off), MSG_NOSIGNAL);
                if (w <= 0) return;
                off += w;
            }
        }
    }
}

static int cmd_serve(const char *sockpath, int port) {
    signal(SIGPIPE, SIG_IGN);
    signal(SIGCHLD, on_sigchld);
    unlink(sockpath);
    int srv = socket(AF_UNIX, SOCK_STREAM, 0);
    if (srv < 0) { perror("socket"); return 1; }
    struct sockaddr_un a;
    memset(&a, 0, sizeof(a));
    a.sun_family = AF_UNIX;
    if (strlen(sockpath) >= sizeof(a.sun_path)) { fprintf(stderr, "socket path too long\n"); return 1; }
    strncpy(a.sun_path, sockpath, sizeof(a.sun_path) - 1);
    if (bind(srv, (struct sockaddr *)&a, sizeof(a)) < 0) { perror("bind"); return 1; }
    chmod(sockpath, 0666);
    if (listen(srv, 128) < 0) { perror("listen"); return 1; }
    for (;;) {
        int c = accept(srv, NULL, NULL);
        if (c < 0) { if (errno == EINTR) continue; break; }
        pid_t pid = fork();
        if (pid == 0) {
            close(srv);
            int u = tcp_connect(port);
            if (u < 0) { close(c); _exit(0); }
            relay(c, u);
            close(u); close(c);
            _exit(0);
        }
        close(c);
    }
    close(srv);
    return 0;
}

/* 发送一个 HTTP POST 到飞牛开放 API 的 unix socket，返回 malloc 的响应正文 */
static char *api_call(const char *req, const char *appname, const char *data_json, size_t *outlen) {
    const char *sockpath = "/var/run/trim_open_gateway_apiscope.socket";
    const char *token = getenv("TRIM_API_TOKEN");
    if (token == NULL) token = "";
    char body[2048];
    snprintf(body, sizeof(body),
             "{\"reqId\":\"1\",\"req\":\"%s\",\"appName\":\"%s\",\"data\":%s}",
             req, appname, data_json);
    size_t blen = strlen(body);
    char hdr[2048];
    int hlen = snprintf(hdr, sizeof(hdr),
        "POST /api/v1/trimapp HTTP/1.1\r\n"
        "Host: localhost\r\n"
        "Content-Type: application/json\r\n"
        "Authorization: Bearer %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n\r\n", token, blen);
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) return NULL;
    struct sockaddr_un a;
    memset(&a, 0, sizeof(a));
    a.sun_family = AF_UNIX;
    strncpy(a.sun_path, sockpath, sizeof(a.sun_path) - 1);
    if (connect(fd, (struct sockaddr *)&a, sizeof(a)) < 0) { close(fd); return NULL; }
    size_t off = 0;
    while (off < (size_t)hlen) {
        ssize_t w = send(fd, hdr + off, (size_t)hlen - off, 0);
        if (w <= 0) { close(fd); return NULL; }
        off += (size_t)w;
    }
    off = 0;
    while (off < blen) {
        ssize_t w = send(fd, body + off, blen - off, 0);
        if (w <= 0) { close(fd); return NULL; }
        off += (size_t)w;
    }
    size_t cap = 8192, len = 0;
    char *resp = (char *)malloc(cap);
    if (!resp) { close(fd); return NULL; }
    for (;;) {
        if (len + 4096 > cap) { cap *= 2; char *np = (char *)realloc(resp, cap); if (!np) { free(resp); close(fd); return NULL; } resp = np; }
        ssize_t n = recv(fd, resp + len, cap - len - 1, 0);
        if (n <= 0) break;
        len += (size_t)n;
    }
    close(fd);
    resp[len] = '\0';
    char *sep = strstr(resp, "\r\n\r\n");
    char *bodyp = sep ? sep + 4 : resp;
    size_t bl = strlen(bodyp);
    char *out = (char *)malloc(bl + 1);
    if (!out) { free(resp); return NULL; }
    memcpy(out, bodyp, bl + 1);
    free(resp);
    if (outlen) *outlen = bl;
    return out;
}

static int cmd_folders(const char *appname, int uid) {
    char data[128];
    char *r1 = api_call("trim.file.getSharedAccessibleFolders", appname, "{}", NULL);
    if (r1) { printf("%s\n", r1); free(r1); }
    else { printf("{\"code\":-1,\"msg\":\"unavailable\"}\n"); }
    if (uid > 0) {
        snprintf(data, sizeof(data), "{\"uid\":%d}", uid);
        char *r2 = api_call("trim.file.getUserAccessibleFolders", appname, data, NULL);
        if (r2) { printf("%s\n", r2); free(r2); }
        else { printf("{\"code\":-1,\"msg\":\"unavailable\"}\n"); }
    } else {
        printf("{\"code\":-1,\"msg\":\"no-uid\"}\n");
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc >= 4 && strcmp(argv[1], "serve") == 0) {
        return cmd_serve(argv[2], atoi(argv[3]));
    }
    if (argc >= 4 && strcmp(argv[1], "folders") == 0) {
        return cmd_folders(argv[2], atoi(argv[3]));
    }
    fprintf(stderr, "usage: fnos-bridge serve <sock> <port> | folders <appname> <uid>\n");
    return 1;
}
