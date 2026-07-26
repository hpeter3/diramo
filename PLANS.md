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

# MDI (ETSI TS 102 820)
## TAG Items 
- *ptr (16 bytes) [Protocol type and revision]
- dlfc (12 bytes) [DRM logical frame count]
- fac_ (17 bytes for DRM mode A-D, 23* for mode E) [Fast access channel]
- sdc_ (variable according to ETSI, 24 to 218* bytes) [Service description channel]
  - "This TAG Item shall only be included in the MDI Packet containing the data for the first logical frame in each transmission super-frame. This TAG Item shall not be included in any other MDI Packets." 
- sdci (variable, 12 to 21 bytes) [Service description channel information]
  -  ETSI TS 102 820 page 15. 5.1.5
- robm (9* bytes)[Robustness mode]
  - 0x00 = mode A
  - 0x01 = mode B
  - 0x02 = mode C
  - 0x03 = mode D
  - 0x04 = mode E 
- str0 (32 to 3630 bytes)[Stream 0]
  - MSC stream data 
- str1 (32 to 3630 bytes)[Stream 1]
  - MSC stream data 
- str2 (32 to 3630 bytes)[Stream 2]
  - MSC stream data 
- str3 (32 to 3630 bytes)[Stream 3]
  - MSC stream data 
- info (unknown)
  -  "an arbitrary number of bytes encoding a text string using UTF-8 (ISO/IEC 10646 [3]). No fixed purpose is defined for this string, however it is envisaged that the value may be displayed by a DRM Modulator. This could be used for any purpose, for example to identify the DRM Multiplex or the DRM Multiplexer providing the MDI Packets being processed or to provide warnings, additional information, statistics, etc."
  -  We can place statistics here as JSON perhaps

# Multimedia Object Transfer (MOT)
- TODO!
- ETSI EN 301 234
- ETSI TS 101 499
## MOT SlideShow
## MOT Text

# DRM Time
- TODO!
- ETSI TS 102 820
- "DRM Time" implementation
- std::chrono
  - std::chrono::gps_clock
  - std::chrono::system_clock
  - maybe: https://en.cppreference.com/c/chrono/timespec
  - create similar implentation as gps_clock --> DRM Clock
  - 400 ms --> 3x400 ms Superframe 

# MDI Mux
- TODO!
- MDI Inputs
  - get str0-3 from MDI input --> MDI Mux ---> TX with those str0-3 with other TAG items from MDI Mux
- create .pcap dumps as well
- a "DRM FAC,SDC + MSC" class, mux or something similar: actual implementations (not just the TAGs!) 


# Configs, settings
 - We could use Crow C++ and JSON with a web UI frontend (initially it could be just a simple javascript site without any fancy frameworks)
 - Drogon C++ as alternative
 - startup could look like this:
  - config.json -> MultiplexConfig helper -> get relevant SDC data
  - relevant data includes:
    -  robustness mode, 
    - spectrum occupancy
    - interleaver, 
    - multiplex protection mode (EEP, UEP) + level, 
    - streams, 
    - "services" -> serviceId, label, language, audio/MOT/journaline info