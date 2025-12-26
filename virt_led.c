#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/cdev.h>
#include <linux/device.h>

#define DEVICE_NAME "virt_led"
#define CLASS_NAME  "virt"

#define LED_ON  1
#define LED_OFF 0

static int major;
static struct class *virt_class;
static struct cdev virt_cdev;

static int led_status = LED_OFF;

/* ---------------- File Operations ---------------- */

static int virt_open(struct inode *inode, struct file *file)
{
    pr_info("virt_led: device opened\n");
    return 0;
}

static int virt_release(struct inode *inode, struct file *file)
{
    pr_info("virt_led: device closed\n");
    return 0;
}

static ssize_t virt_write(struct file *file,
                          const char __user *buf,
                          size_t len,
                          loff_t *off)
{
    char kbuf;

    if (copy_from_user(&kbuf, buf, 1))
        return -EFAULT;

    if (kbuf == '1') {
        led_status = LED_ON;
        pr_info("virt_led: LED ON\n");
    } else if (kbuf == '0') {
        led_status = LED_OFF;
        pr_info("virt_led: LED OFF\n");
    } else {
        pr_err("virt_led: Invalid value\n");
    }

    return len;
}

static ssize_t virt_read(struct file *file,
                         char __user *buf,
                         size_t len,
                         loff_t *off)
{
    char out;

    if (*off > 0)
        return 0;

    out = led_status ? '1' : '0';

    if (copy_to_user(buf, &out, 1))
        return -EFAULT;

    *off = 1;
    return 1;
}

/* ---------------- IOCTL ---------------- */

#define VIRT_LED_MAGIC 'L'
#define LED_ON_CMD     _IO(VIRT_LED_MAGIC, 0)
#define LED_OFF_CMD    _IO(VIRT_LED_MAGIC, 1)

static long virt_ioctl(struct file *file,
                       unsigned int cmd,
                       unsigned long arg)
{
    switch (cmd) {
    case LED_ON_CMD:
        led_status = LED_ON;
        pr_info("virt_led: ioctl LED ON\n");
        break;

    case LED_OFF_CMD:
        led_status = LED_OFF;
        pr_info("virt_led: ioctl LED OFF\n");
        break;

    default:
        return -EINVAL;
    }

    return 0;
}

/* ---------------- File Ops Struct ---------------- */

static struct file_operations fops = {
    .owner          = THIS_MODULE,
    .open           = virt_open,
    .release        = virt_release,
    .read           = virt_read,
    .write          = virt_write,
    .unlocked_ioctl = virt_ioctl,
};

/* ---------------- Module Init / Exit ---------------- */

static int __init virt_init(void)
{
    dev_t dev;

    alloc_chrdev_region(&dev, 0, 1, DEVICE_NAME);
    major = MAJOR(dev);

    cdev_init(&virt_cdev, &fops);
    cdev_add(&virt_cdev, dev, 1);

    virt_class = class_create(CLASS_NAME);
    device_create(virt_class, NULL, dev, NULL, DEVICE_NAME);

    pr_info("virt_led: driver loaded (major=%d)\n", major);
    return 0;
}

static void __exit virt_exit(void)
{
    dev_t dev = MKDEV(major, 0);

    device_destroy(virt_class, dev);
    class_destroy(virt_class);
    cdev_del(&virt_cdev);
    unregister_chrdev_region(dev, 1);

    pr_info("virt_led: driver unloaded\n");
}

module_init(virt_init);
module_exit(virt_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("You");
MODULE_DESCRIPTION("Virtual LED Character Driver");

