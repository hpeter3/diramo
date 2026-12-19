# Diramo - Open Source Digital Radio Mondiale Content Server
### TODO list:
- create a main loop in main.cpp (test_400ms_AF.cpp as a base)
- review the Configurator, especially the TODOs inside (the current state isn't ideal)
- MOT data group conversion to be DRM compatible
- finish the FAC repetition patterns etc.
- review inc/SDC.hpp and inc/FAC.hpp
- implement SDC data type 15
- implement a signaling for the data rates (the actual rate can be seen in Dream, like: "71.96 kbps EEP AAC Mono")
  - MSCCapacity.cpp
  - find out if it's fixed or derived from a combination of factors like MSC and SDC mode (16-QAM/64-QAM etc), MSC protection level, robustness mode, spectrum occupancy etc.
- review BitIO.cpp and .hpp (mainly the templates needs some verifying if it's actually doing what its supposed to do)
- DRM time, timestamps
- research needed: AT LEAST 400ms, avg 400ms, or a normal distribution around 400ms for each DRM frame
 
- Later:
  - audio (xHE-AAC)
    - prerecorded and live audio too 
  - different architectures (mainly x86_64 and ARM)
  
