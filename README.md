# Diramo - Open Source Digital Radio Mondiale Content Server

> [!CAUTION]
> ### This software is in a pre-alpha state and is not intended for production use yet.

## Prerequisites
### Fedora 44/45:
```bash
sudo dnf in boost-devel boost-json
```

## testing
make sure you're in the root dir of the project (something like ~/diramo)
```bash
cmake -S . -B build -DTEST=ON
cmake --build build -j
ctest --test-dir build -VV
```
### Wireshark:
select the loopback interface

filter:  ```
          dcp-tpl && !icmp
        ```
