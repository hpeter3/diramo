# DCP (ETSI TS 102 821)
## DCP Profile
- We shall use Profile C for simplicity (No PFT)
## DCP structure
- AF -> TAG Items -> AF CRC at the end "physically"
- PFT is omitted
## AF packet structure
- AF Header (10 bytes)
  - SYNC (2 bytes) --> two-byte ASCII representation of "AF"
  - LEN (4 bytes) [ length of the payload in bytes]
  - SEQ (2 bytes) [ Sequence number]
  - AR (1 byte) [ AF protocol Revision]
    - CF (1 bit) [CRC Flag]
    - MAJ (3 bits) [major revision of the AF protocol in use]
    - MIN (4 bits) [minor revision of the AF protocol in use]
  - PT (1 byte) [Protocol Type] --> the value of this is ALWAYS the ASCII letter 'T'
- Payload (LEN bytes)
- CRC (2 bytes)
