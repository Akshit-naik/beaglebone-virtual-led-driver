# beaglebone-virtual-led-driver
# Virtual LED Character Device Driver (No Hardware)

## Overview

This project implements a **pseudo (virtual) character device driver** in the Linux kernel that simulates an LED device **without any physical hardware**.

The driver exposes a device node:

```
/dev/virt_led
```

User space applications can:

* Turn the LED **ON/OFF** by writing values
* Read the current LED status
* Control the LED using **ioctl**

All LED actions are **logged in the kernel log (`dmesg`)**, mimicking real embedded LED/GPIO drivers.

---

## Features

* Linux **character device driver**
* Dynamic device node creation
* Supports:

  * `open()`
  * `read()`
  * `write()`
  * `ioctl()`
* Safe user ↔ kernel data transfer using:

  * `copy_from_user()`
  * `copy_to_user()`
* No hardware dependency
* Suitable for **learning, interviews, and kernel fundamentals**

---

## Device Behavior

| Operation                | Action             |
| ------------------------ | ------------------ |
| `echo 1 > /dev/virt_led` | LED ON             |
| `echo 0 > /dev/virt_led` | LED OFF            |
| `cat /dev/virt_led`      | Returns `1` or `0` |
| `ioctl(LED_ON_CMD)`      | LED ON             |
| `ioctl(LED_OFF_CMD)`     | LED OFF            |

Install dependencies:

```bash
sudo apt update
sudo apt install build-essential linux-headers-$(uname -r)
```

---

## Build Instructions

Compile the kernel module:

```bash
make
```

Output:

```
virt_led.ko
```

---

## Load the Driver

Insert the module:

```bash
sudo insmod virt_led.ko
```

Verify:

```bash
dmesg | tail
```

Expected log:

```
virt_led: driver loaded (major=XXX)
```

---

## Device Node Verification

Check device node:

```bash
ls -l /dev/virt_led
```

Expected:

```
crw-rw---- 1 root root <major>, 0 /dev/virt_led
```

---

## Userspace Usage (Basic)

### Turn LED ON

```bash
echo 1 | sudo tee /dev/virt_led
```

### Turn LED OFF

```bash
echo 0 | sudo tee /dev/virt_led
```

### Read LED Status

```bash
cat /dev/virt_led
```

Output:

```
1
```

or

```
0
```

---

## IOCTL Support

### IOCTL Commands

| Command       | Description  |
| ------------- | ------------ |
| `LED_ON_CMD`  | Turn LED ON  |
| `LED_OFF_CMD` | Turn LED OFF |

### Compile ioctl Test App

```bash
gcc -Wall -Wextra led_ioctl.c -o led_ioctl
```

### Run

```bash
sudo ./led_ioctl
```

Kernel log:

```bash
dmesg | tail
```

Expected:

```
virt_led: ioctl LED ON
virt_led: ioctl LED OFF
```

---

## Unload the Driver

```bash
sudo rmmod virt_led
```

Verify:

```bash
dmesg | tail
```

---

## Kernel Concepts Demonstrated

* Character device registration (`alloc_chrdev_region`)
* `cdev` initialization and management
* File operations (`struct file_operations`)
* User ↔ kernel memory safety
* IOCTL command handling
* Kernel logging (`printk` / `pr_info`)
* Device class and auto node creation

## License

GPL

---

## Author

Akshit Naik

---

