all: tinyctr

tinyctr: main.go
	go build -o $@ .

rootfs:
	./tests/get_rootfs.sh

check: tinyctr
	sudo ./tests/check.sh

clean:
	rm -f tinyctr

distclean: clean
	rm -rf rootfs

.PHONY: all rootfs check clean distclean
