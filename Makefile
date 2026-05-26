# SPDX-License-Identifier: GPL-2.0
#
# Out-of-tree kernel build wrapper.
#
# Usage:
#   make              Build usb_hid_kernel_module.ko
#   make clean        Remove generated kernel build artifacts
#   make check        Build with extra kernel warnings enabled

KDIR ?= /lib/modules/$(shell uname -r)/build
PWD  := $(shell pwd)

.PHONY: all clean check

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

check:
	$(MAKE) -C $(KDIR) M=$(PWD) W=1 modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
