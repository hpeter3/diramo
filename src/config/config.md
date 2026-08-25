## currently we don't support audio yet!!!!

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
- programmeType (only if it's an Audio!!!)
- applicationIdentifier (only if it's Data, for more info: ETSI TS 101 968 V1.4.1 4.2 FAC Application identifiers... we shall use '4' for SlideShow )
- audioDataFlag
- serviceDescriptor
- components
- application
  - packetMode: packet or Synchronous
  - dataUnitIndicator: "singlePackets" or "dataUnits"
  - packetId
  - applicationDomain: "DAB" see: ETSI TS 101 499 V3.1.1 6.1

## MDI URI
- mdiURI
  - according to ETSI TS 102 821 Annex C
- crc
  - global CRC flag


## FAC Application identifiers (from ETSI TS 101 968 V1.4.1 4.2)
"4.2 FAC Application identifiers
The FAC service information contains a field to indicate the data application identifier. This is to allow a scanning
receiver to quickly decide if the application is useful or whether to continue to scan.
The application identifier is only available to stand alone data services, not data applications carried with audio services.
Table 1 provides the interpretation of the application identifier field.
ETSI
ETSI TS 101 968 V1.4.1 (2020-11)9
Table 1: Application identifiers
Decimal number | Application identifier

0 application is only signalled in the SDC
1 Electronic Programme Guide (see [6] and [7])
2 Journaline (see [8])
3 TMC (see [9])
4 SlideShow (see [10])
5 to 29 reserved for future definition
30 Warning/Alarm indicator; application is only signalled in the SDC
31 skip indicator
NOTE 1: The value 0 shall be used for proprietary applications.
NOTE 2: The Warning/Alarm indicator is to allow for low power
receiver implementations to recognize an active
Warning/Alarm announcement before full decoding of the
SDC is completed.
NOTE 3: The skip indicator is to allow for engineering test
transmissions to be ignored by standard receivers"
