#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>    


#define VIRT_LED_MAGIC 'L'
#define LED_ON_CMD  _IO(VIRT_LED_MAGIC, 0)
#define LED_OFF_CMD _IO(VIRT_LED_MAGIC, 1)

int main(void)
{
    int fd = open("/dev/virt_led", O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    ioctl(fd, LED_ON_CMD);
    sleep(1);
    ioctl(fd, LED_OFF_CMD);

    close(fd);
    return 0;
}

