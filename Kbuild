# SPDX-License-Identifier: GPL-2.0
#
# Kbuild file for the out-of-tree USB HID kernel module template.
#
# The final module object is `usb_hid_kernel_module.ko`. Each source file owns
# one concern so real driver behavior can be added without turning the probe path
# into a monolith.

obj-m += usb_hid_kernel_module.o

usb_hid_kernel_module-y := \
	src/uhkm_main.o \
	src/uhkm_hid.o \
	src/uhkm_device.o \
	src/uhkm_report.o \
	src/uhkm_output.o \
	src/uhkm_debugfs.o

ccflags-y += -I$(src)/include
