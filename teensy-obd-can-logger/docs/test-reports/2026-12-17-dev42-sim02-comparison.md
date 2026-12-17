# SIM_02 four- and eight-ECU comparison

17 December 2026 | Offline file audit for SkiDrive 1.2.1-dev42

## Scope

Compare SIM_02_Petrol_4ECU_100.log and SIM_02_Petrol_8ECU_100.log under tests/bench/diagra-petrol with the shared config_obd.json. The operator reported changing only the imported file. The four-ECU bench run showed LINK LOST.

## Checks and result

The two headers and all 409 raw request records matched, including timestamps. Each contains nine startup requests and four rounds of 100 configured requests. Decoded TX and RX payload lines matched the raw frames. The four-ECU file has 520 replies from 7E8–7EB at offsets of 5–14 ms. The eight-ECU file has 668 replies from 7E8–7EF at 5–26 ms.

For every configured request in each round, the actual responder set matched the advertised support bits. Mapping the upper four IDs back onto the lower four and merging identical replies reproduces the four-ECU polling responses. No request or support-map mismatch specific to the four-ECU file was found.

## Limitations and next action

These checks passed offline. They cannot establish DiagRA S import behavior or confirm hardware settings. In 4ECU_TEST_2.asc the analyzer recorded only error frames, so a PID decoding issue cannot be established. Using the known working session, check the first 7DF request with an independent CAN trace immediately before and after switching files. If valid frames disappear, inspect simulator channel activation and bus timing before changing response definitions.
