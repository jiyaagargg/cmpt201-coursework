/*
 * 1. What is the address of the server it is trying to connect to (IP address and port number).
   127.0.0.1 (localhost) on port 8000, from #define ADDR and #define PORT.

2. Is it UDP or TCP? How do you know?
   TCP. The socket uses SOCK_STREAM (UDP would be SOCK_DGRAM) and it calls connect().

3. The client is going to send some data to the server. Where does it get this data from? How can
you tell in the code? From the keyboard (stdin). The loop does read(STDIN_FILENO, buf, BUF_SIZE)
then write(sfd, buf, num_read).

4. How does the client program end? How can you tell that in the code?
   The loop only runs while read() returns more than 1 byte, so it ends on an empty line
   (just Enter = 1 byte) or Ctrl-D (EOF = 0). Then it calls close(sfd) and exit(EXIT_SUCCESS).
*/

#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8000
#define BUF_SIZE 64
#define ADDR "127.0.0.1"

#define handle_error(msg)                                                                          \
  do {                                                                                             \
    perror(msg);                                                                                   \
    exit(EXIT_FAILURE);                                                                            \
  } while (0)

int main() {
  struct sockaddr_in addr;
  int sfd;
  ssize_t num_read;
  char buf[BUF_SIZE];

  sfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sfd == -1) {
    handle_error("socket");
  }

  memset(&addr, 0, sizeof(struct sockaddr_in));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  if (inet_pton(AF_INET, ADDR, &addr.sin_addr) <= 0) {
    handle_error("inet_pton");
  }

  int res = connect(sfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_in));
  if (res == -1) {
    handle_error("connect");
  }

  while ((num_read = read(STDIN_FILENO, buf, BUF_SIZE)) > 1) {
    if (write(sfd, buf, num_read) != num_read) {
      handle_error("write");
    }
    printf("Just sent %zd bytes.\n", num_read);
  }

  if (num_read == -1) {
    handle_error("read");
  }

  close(sfd);
  exit(EXIT_SUCCESS);
}
