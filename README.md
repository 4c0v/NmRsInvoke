# NmRsInvoke
Somewhat of what I know about Euphoria and this invoker and overall randomness 

## How it works?
Pattern scan and resolve the call target which the E8 opcode sits 18 bytes into the match thus the destination is computed as call plus 5 plus *(int32_t*)(call + 1) which is the standard rel32 resolution and the address after the 5 byte instruction plus the signed displacement which `0x1116F36B` is the joaat hash of the lowercased string `CGrabHelper` which the pool sizes come from `gameconfig.xml` which at startup each pool based class is created with said size and that size is read from `gameconfig.xml` where each pool is an entry with a name and a PoolSize value and so names are stored as hashes which was easy to find and so when the config is loaded the entry names are hashed with joaat `atStringHash` which lowercases the string first then the game never compares pool names as text it keeps a table of hash to size and so on that matches the instruction bytes in the pattern mov rcx `[config]` mov edx `0x1116F36B` mov r8d default call `GetSizeOfPool` which the function looks the hash up in the table and returns the configured size or default if the entry is missing

## Does this change the gameconfig?
Simply no. It happens at runtime in the sense that nothing on disk is changed and the `.exe` stays unchanged and the change is only in the running process memory

## Message UIDs
`ART`/`XRT` turns a message name into a UID with `NMutils::hashString` which is sdbm thus `h = c + (h << 6) + (h << 16) - h` `ArtMessages::HashString` mirrors it so the uid printed next to each message is what the engine sees `NmRsInvokeUIDs.h` holds the fixed UIDs for `directInvoke()` on the `NmRsEngine` side shared between RAGE and the game which they live in the range `nmInvoke_Start` 0x1000 to `nmInvoke_End` 0x2000 and both ends must not change or the UIDs will differ between RAGE and the game and the range check in directInvoke() will break new ones are added in between as `nmInvoke_<description>`
`ArtMessages::NameFromUid` maps a UID back to a name first checking the invoke enum and then hashing every known message name It is meant for a `directInvoke` hook which isn't implemented yet

## Legals
NmRsInvoke is primarily distributed under the terms of the BSD 2-Clause license. See [LICENSE](LICENSE)
