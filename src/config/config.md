
## channelParameters
- ETSI ES 201 980 6.3.3 FAC Channel Parameters
- robustnessMode
  - mode A-D also implies RMFlag = 0, mode E -> RMFlag = 1
- spectrumOccupancy
  - RM flag = 0:
    - 0: 4,5 kHz
    - 1: 5 kHz
    - 2: 9 kHz
    - 3: 10 kHz
    - 4: 18 kHz
    - 5: 20 kHz
    - other values reserved
  - RM flag = 1:
    - 0: 100 kHz (mode E)
    - other values reserved
- interleaverDepth
  - RM flag = 0:
    - 0: long, 2s
    - 1: short, 400ms
  - RM flag = 1:
    - 0: 600ms
    - 1: reserved
- sdcMode
  - RM flag = 0:
    - 0: 16-QAM with code rate = 0,5
    - 1: 4-QAM with code rate = 0,5      
  - RM flag = 1:
    - 0: 4-QAM with code rate = 0,5
    - 1: 4-QAM with code rate = 0,25
- mscMode
  - in ES 201 980 6.3.3; this is a 2 bit field
  - RM flag = 0:
    - 00: 64-QAM -> 0
    - 01: reserved
    - 10: reserved
    - 11: 16-QAM -> 1
  - RM flag = 1:
    - 00: 16-QAM -> 0
    - 01: reserved
    - 10: reserved
    - 11: 4-QAM -> 1
- mscProtection
  - partA
  - partB
  - context:
    - ETSI ES 201 980 7.5.1 Coding the MSC 
    - ETSI ES 201 980 6.2.3 Building the MSC
    - ETSI ES 201 980 Annex C
    - ETSI ES 201 980 Annex J
    - EEP: 
      - no Part A (length == 0)
      - PArt A portection level is 0
      - Part B carries the MSC, single protection level
    - UEP:
      - Part A exists
      - Two protection levels:
        - Part A is the higher-protected part
        - Part B has a different protection level (lower)
    - TODO: what if part A exists and protection levels match? EEP?

## mscStreams

## services 
- ETSI ES 201 980 6.3.4 Service Parameters
- id
- serviceID
- country
- languageCode
- language
- programmeType
- audioDataFlag
- serviceDescriptor
- components


## MDI URI
- mdiURI
  - according to ETSI TS 102 821 Annex C
- crc
  - global CRC flag