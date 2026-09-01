# Diramo - Open Source Digital Radio Mondiale Content Server

## Prerequisites
### Fedora 44:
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
