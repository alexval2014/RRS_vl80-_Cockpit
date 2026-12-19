# CURRENT_CONTEXT

Repository: alexval2014/RRS_vl80-_Cockpit
Branch: RRS_vl80_Cockpit
Base HEAD: abee7d8734783c568e6701f9b5ca6854cadaf8ce

KLUB-02.5: imported 61 upstream files. KLUB-03.4 committed optional CMake; KLUB-03.5 static paths/resources PASS, actual build deferred by user. KLUB-04.2: instantiate KLUB and SpeedMap when build option ON. KLUB-04.3: feed existing section voltage (provisional Shield_210 N0), position, railway coordinate, wheel speed, ALSN, EPK key and vigilance buttons. KLUB-04.4: shadow step enabled after input publication; no control authority. SpeedMap::step is empty in audited RRS revision. Classic safety unchanged. RRS profile fields verified at 894087875ce9277236f5fa391154b148a6758da1. 110 km/h and section length provisional; full train length and dedicated power switch open. KLUB-04.5: load route topology/stations.conf using upstream EP1m path and parser. Missing file is optional; no fabricated station data. KLUB-04.6: partial static audit of CMake, init/step and EPK/traction paths; build/runtime and ownership/topology direction verification open. Next KLUB-05.1: authority selection design and audit active cab/EPK interlocks before enabling control. Audit upstream EPK state on power loss and missing topology before granting authority. R5/master/WT32 excluded. See AGENTS.md.
