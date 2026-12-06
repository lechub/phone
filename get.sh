#!/bin/sh
#

timestamp=$(date +%Y-%m-%d-%T)

mkdir -p "${timestamp}"

mv config.txt "${timestamp}"

mv config.cpp "${timestamp}"
mv config.h "${timestamp}"

mv Dial.cpp "${timestamp}"
mv Dial.h "${timestamp}"

mv main.cpp "${timestamp}"
mv main.h "${timestamp}"

mv mygpio.cpp "${timestamp}"
mv mygpio.h "${timestamp}"

mv phone.cpp "${timestamp}"
mv phone.h "${timestamp}"

mv SplitPrg.cpp "${timestamp}"
mv SplitPrg.h "${timestamp}"

mv Scenario.cpp "${timestamp}"
mv Scenario.h "${timestamp}"

mv mylog.h "${timestamp}"

wget 192.168.1.103/workspaceC/kosc2/src/config.txt

wget 192.168.1.103/workspaceC/kosc2/src/config.cpp
wget 192.168.1.103/workspaceC/kosc2/src/config.h

wget 192.168.1.103/workspaceC/kosc2/src/Dial.cpp
wget 192.168.1.103/workspaceC/kosc2/src/Dial.h

wget 192.168.1.103/workspaceC/kosc2/src/main.cpp
wget 192.168.1.103/workspaceC/kosc2/src/main.h

wget 192.168.1.103/workspaceC/kosc2/src/mygpio.cpp
wget 192.168.1.103/workspaceC/kosc2/src/mygpio.h

wget 192.168.1.103/workspaceC/kosc2/src/phone.cpp
wget 192.168.1.103/workspaceC/kosc2/src/phone.h

wget 192.168.1.103/workspaceC/kosc2/src/SplitPrg.cpp
wget 192.168.1.103/workspaceC/kosc2/src/SplitPrg.h

wget 192.168.1.103/workspaceC/kosc2/src/Scenario.cpp
wget 192.168.1.103/workspaceC/kosc2/src/Scenario.h

wget 192.168.1.103/workspaceC/kosc2/src/mylog.h


