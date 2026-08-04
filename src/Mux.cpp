/*
the chain would look like something like this:

FAC call:
    - FAC gets config from XML via a Configurator
    - FACImplementation
        - FAC repetition pattern (A1A1.....)
        - FAC encode()
            - encodeChannel()
            - encodeService()
            - calculate CRC8
            - append CRC8 to bitstream

SDC call:
    - SDC gets config from XML via a Configurator
    - TODO expand

MSC call:
    - TODO EXPAND!


handle reconfigurations

Frame and SuperFrame creator
    - FAC, SDC, MSC calls (SDC only in SuperFrame)

send out Frame (check if it's time to send a SuperFrame or a Frame)

each SuperFrame contains 3 Frames
    - FAC always present
    - SDC only in the first frame ( if framecount % 3 == 0, superFrame creator should be called here)
    - MSC always present

*/