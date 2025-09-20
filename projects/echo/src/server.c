#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <netinet/in.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define ECHO_SERVER_ADDR INADDR_LOOPBACK
#define ECHO_SERVER_PORT 8080

int main(int argc, char *argv[]) {
  int port, listenfd, n;
  if (argc > 1) {
    port = atoi(argv[1]);
  } else {
    port = ECHO_SERVER_PORT;
  }

  struct in_addr addr;
  memset(&addr, 0, sizeof(addr));
  if (argc > 2) {
    int rt = inet_pton(AF_INET, argv[2], &addr);
    if (rt <= 0) {
      char buf[INET_ADDRSTRLEN];
      int n = snprintf(buf, sizeof(buf), "inet_pton(%s)", argv[2]);
      if (n >= sizeof(buf)) {
        perror("snprintf");
      } else {
        perror(buf);
      }
    }
  } else {
    addr.s_addr = htonl(ECHO_SERVER_ADDR);
  }

  // create echo server address
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(port);
  servaddr.sin_addr = addr;

  listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd < 0) {
    perror("socket");
  }

  int true = 1;
  n = setsockopt(listenfd, SOL_IP, SO_REUSEADDR, &true, sizeof(true));
  if (n < 0) {
    perror("setsockopt(SO_REUSEADDR)");
  }

  // bind address
  n = bind(listenfd, (const struct sockaddr *)&servaddr, sizeof(servaddr));
  if (n < 0) {
    perror("bind");
  }

  listen(listenfd, SOMAXCONN);

  for (;;) {
    struct sockaddr_in clientaddr;
    socklen_t addrsize = sizeof(clientaddr);
    int clientfd = accept(listenfd, (struct sockaddr *)&clientaddr, &addrsize);
    char buf[1024];
    size_t offset = 0;
    for (;;) {
      ssize_t n = recv(clientfd, buf + offset, sizeof(buf) - offset, 0);
      if (n <= 0) {
        perror("recv");
        break;
      }
      offset += n;

      char *newline;
      while ((newline = memchr(buf, '\n', offset))) {
        // echo message back
        ssize_t line_len = newline - buf + 1;
        n = send(clientfd, buf, line_len, 0);

        // shift leftover bytes
        offset -= line_len;
        memmove(buf, newline + 1, offset);
      }
    }
    close(clientfd);
  }
}
