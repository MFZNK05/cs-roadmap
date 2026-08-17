# Out-of-tree kernel module build. Needs matching headers:
#   sudo apt install linux-headers-$(uname -r)
KDIR ?= /lib/modules/$(shell uname -r)/build

all:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean

test:
	./tests/check.sh

.PHONY: all clean test
