# IOT-Greenhouse sample

(See the README.md file in the upper level 'examples' directory for more information about examples.)

This is the simplest buildable example. The example is used by command `idf.py create-project`
that copies the project to user specified path and set it's name. For more information follow the [docs page](https://docs.espressif.com/projects/esp-idf/en/latest/api-guides/build-system.html#start-a-new-project)



## How to use this project
Configure Wi-Fi and MQTT options via `idf.py menuconfig` (under "Project Configuration") or by editing `sdkconfig.defaults`.

Required options (configure before building):
- `WIFI_SSID`, `WIFI_PASSWORD`
- `MQTT_BROKER_URI`, `MQTT_USERNAME`, `MQTT_PASSWORD`

Build steps:

1. Install and set up ESP-IDF per the official docs.
2. (Optional) Edit `sdkconfig.defaults` with placeholder values.
3. Run `idf.py menuconfig` to review/change options.
4. Build: `idf.py build`
5. Flash and monitor: `idf.py -p PORT flash monitor`

## Example folder contents

The project **sample_project** contains one source file in C language [main.c](main/main.c). The file is located in folder [main](main).

ESP-IDF projects are built using CMake. The project build configuration is contained in `CMakeLists.txt`
files that provide set of directives and instructions describing the project's source files and targets
(executable, library, or both). 

Below is short explanation of remaining files in the project folder.

```
├── CMakeLists.txt
├── main
│   ├── CMakeLists.txt
│   ├── main.c
│   ├── mqtt.c
│   ├── mqtt.h
│   ├── dht11.c
│   ├── dht11.h
│   ├── tsl2591.c
│   ├── tsl2591.h
│   ├── pump.c
│   ├── pump.h
│   ├── rgb.c
│   └── rgb.h
├── sdkconfig.defaults
└── README.md
```
Additionally, the sample project contains Makefile and component.mk files, used for the legacy Make based build system. 
They are not used or needed when building with CMake and idf.py.
