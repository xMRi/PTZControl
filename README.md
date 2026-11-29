[![Release](https://img.shields.io/github/v/release/xMRi/PTZControl?label=Release)](https://github.com/xMRi/PTZControl/releases/latest)
[![Total downloads](https://img.shields.io/github/downloads/xMRi/PTZControl/total?label=Total%20downloads)](https://github.com/xMRi/PTZControl/releases)

# PTZControl

PTZControl is an open-source PTZ (pan, tilt, zoom) camera controller
for Windows. Control up to three cameras, save and recall camera
presets, and use global hotkeys while OBS or another application
has focus.

Supported models include the Logitech PTZ Pro, PTZ Pro 2, Rally,
Rally Plus, GROUP, and ConferenceCam CC3000e. You can also control
cameras from the command line using tools such as Bitfocus Companion
or Elgato Stream Deck.

[Download the latest release](https://github.com/xMRi/PTZControl/releases/latest)

## Supported Cameras
PTZControl automatically detects Logitech PTZ Pro, PTZ Pro 2, Rally, Rally Plus, GROUP, and ConferenceCam CC3000e cameras.
For other cameras, you can try to force detection by specifying the name (or part of the name) of the cameras in the registry or on the command line.

Internally, all cameras that have one of the following tokens in the name are automatically used:
- *PTZ Pro*
- *Logi Rally*
- *ConferenceCam*
- *Logi Group Camera*

## Behaviour
The program is always in the foreground and was designed to be compact, so that you can hover somewhere over your OBS program and it is really easy to use.
The currently selected preset or home position is shown with a green background on the buttons.
Recalling a preset is simply done by clicking on one of the number buttons. 
Presets are changed by pressing the M button (Memory) followed by a number key. The M button turns red as long as it is active.

All settings are stored in the registry under the branch `HKEY_CURRENT_USER\SOFTWARE\MRi-Software\PTZControl`.
See the command line section too.

### Window Size and Position

The window layout adjusts to the number of detected cameras. Drag a window edge or corner to resize it. The window keeps its aspect ratio, and the buttons and their icons scale with it. The window cannot shrink below the default size for the current camera layout.

PTZControl saves the window position and size when it closes and restores them the next time it starts. If the camera layout has changed, the restored size is adjusted to fit the new layout.

The icons are scaled from the original 16×16 pixel graphics, so they may look blurry at larger window sizes.


### Guard Thread
Unfortunately, we have sometimes had the experience that OBS or the USB bus hangs with a camera. The PTZControl program then usually stops and stops responding because the camera control commands block the application.
Through an internal guard thread, the application can determine that it is no longer working correctly and terminates automatically.
Otherwise you would have to use the task manager and this can take a lot of time to terminate the application in the hustle and bustle of a livestream.

### Logitech Motion Control
The Logitech cameras have their own interface for pan/tilt control. This moves the camera in X/Y axes by a certain step value. This control is a special Logitech feature.
If you click on a direction button once, exactly one step pulse is output.
If you hold down a direction button, a pulse is sent to the camera again and again at a certain interval to change the direction.

### Standard Motion Control
This control is the standard when you start the application for the first time.
I have made the experience that this Logitech motion control is a bit rough. Via the normal device control, a pan/tilt is also possible in corresponding motor commands for X/Y direction. This is done by turning on the motor for a specific time interval and turning it off again.
Accordingly, you can adjust the timer interval for Motor on/off accordingly. The default is 70 ms. Values between 70 and 100 are good values.
If you click on a direction button once, the motor is turned on and off again after the corresponding interval.
If the direction button remains pressed, the motor remains switched on for the corresponding direction until the button is released again.
This control seems more effective and accurate to me and is the standard. The disadvantage is that if the timer interval is too small, the camera does not react immediately when a button is clicked. But since precision was more important to me because our camera is installed relatively far away from the podium, I use this setting with a 70 ms timer.

## Normal Hotkeys
The program has several hotkeys that allow a control without the mouse when it has the focus.
- Pan-Tilt control with Left, Right, Up, Down keys.
- Home position with Num-0, Home keys.
- Memory function with the M-key.
- Recall stored position with the numeric keys 1-8 or the numeric key pad keys Num-1 to Num-8.
- Open the settings dialog with Num-Divide or Num-Multiply
- Zoom in/out Page-Up/Down, Num+Plus, Num-Minus
- Select Camera 1. Alt+1, Alt+Num-1, Alt+Page-Up
- Select Camera 2. Alt+2, Alt+Num-2, Alt+Page-Down
- Select Camera 3. Alt+3, Alt+Num-3

## Global Hotkeys
Global hotkeys work even when another application has focus. All shortcuts below use the numeric keypad.

- For camera 1
	- Home position => Windows-Key + 0 (on the numeric key pad) 
	- Memory Position 1-8 => Windows-Key + 1-8 (on the numeric key pad)
- For camera 2
	- Home position => Windows-Key + Ctrl + 0 (on the numeric key pad) 
	- Memory Position 1-8 => Windows-Key + Ctrl + 1-8 (on the numeric key pad)
- For camera 3
	- Home position => Windows-Key + Alt + 0 (on the numeric key pad) 
	- Memory Position 1-8 => Windows-Key + Alt + 1-8 (on the numeric key pad)

PTZControl registers the shortcuts for cameras 2 and 3 only when the corresponding camera is available.


## Command Line Options

Several options can be specified on the command line. Command-line options override the corresponding settings stored in the registry.

| Option                    | Description                                                                                                                                                                                                                      |
| ------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `-device:"<device name>"` | Specifies a camera by matching part of its device name. If `"*"` is specified, any detected camera is accepted.                                                                                                                  |
| `-showdevices`            | Displays a message box after startup showing the names of all detected cameras.                                                                                                                                                  |
| `-noreset`                | By default, a detected camera is moved to its home position (Logitech preset) and the zoom is reset to the maximum wide-angle setting during startup. If `-noreset` is specified, the camera position and zoom remain unchanged. |
| `-noguard`                | Prevents the application from performing a controlled self-termination. This option can be useful for debugging and testing, especially when investigating software defects.                                                     |

## Controlling Cameras via the Command Line

Applications such as *Bitfocus Companion* and *Elgato Stream Deck* can launch external programs. The extended command-line options make it possible to control cameras directly from these devices.

| Option         | Description                                                |
| -------------- | ---------------------------------------------------------- |
| `-<n>`         | Selects camera *n* (`1`, `2`, or `3`). Defaults to camera 1.|
| `-zoom_in`     | Zoom the camera in.                                        |
| `-zoom_+`      | Zoom the camera in.                                        |
| `-zoom_out`    | Zoom the camera out.                                       |
| `-zoom_-`      | Zoom the camera out.                                       |
| `-move_up`     | Tilt the camera upward.                                    |
| `-move_down`   | Tilt the camera downward.                                  |
| `-move_left`   | Pan the camera to the left.                                |
| `-move_right`  | Pan the camera to the right.                               |
| `-n:<n>`       | Execute move/zoom *n* times (`1 <= *n* <=10`). Defaults to 1 |
| `-move_home`   | Move the camera to its home position.                      |
| `-store:<n>`   | Store the current camera position in preset *n* (`1`–`8`). |
| `-restore:<n>` | Restore the camera position from preset *n* (`1`–`8`).     |

Only one camera can be controlled per command-line invocation. To control multiple cameras, invoke the application multiple times.

Only one command can be executed at one time. If multiple options are specified, the first command of the following sequence is executed:

**Home → Pan → Tilt → Zoom → Restore → Store**

### Examples

| Command | Description |
| --- | --- |
| `PTZControl.exe -2 -restore:3` | Recalls preset 3 on camera 2. |
| `PTZControl.exe -move_home` | Moves camera 1 to its home position. |
| `PTZControl.exe -zoom_in -n:5` | Zooms in on camera 1 in five steps. |

### Internal handling

If *PTZControl* is not already running, it starts normally and executes any camera command specified on the command line.

If *PTZControl* is already running, the new instance parses the command-line options and forwards the camera command to the running instance.

Upon successful command-line execution the exe return code is 0.<br>
When the syntax of a command line is incorrect the return code of the exe is 8.<br>
When a command can't be executed the return code of the exe is 16.<br>

## Registry settings
In the registry branch `HKEY_CURRENT_USER\SOFTWARE\MRi-Software\PTZControl\Options` it is possible to preset the following options without using the command line.

**NoReset (DWORD value)**  
- *Value <>0:*  
Has the same function as -noreset on the command line. The current camera and zoom position is maintained when starting the program.
- *Value = 0:*  
When starting the program, you move to the home position and zoom to maximum wide angle. (Default)

**NoGuard (DWORD value)**  
- *Value <>0:*  
A nonzero value disables the guard thread (equivalent to -noguard)
- *Value = 0:*  
The guard thread automatically terminates the application if a blocking of the USB bus is detected. (Default)

## Used interfaces
The program directly uses the camera media control via the Windows SDK (see links in the source code).
For controlling the zoom functions and the preset functions of the PTZ Pro 2, Logitech provided me with some example code with defines from the Lync driver.
Logitech internal interfaces are used for:
- Saving the presets,
- Getting the presets
- For step-by-step Pan Tilt camera control (see also the settings dialog: Check "Use Logitech Camera Motion Control")

Standard controls from the Windows Driver API are used
- For zoom control
- For the timer-controlled PT (Pan Tilt) control (see Settings: no check mark at "Use Logitech Camera Motion Control"). This control is the standard.

The program supports tooltips that you can define them yourself to give the camera presets useful names. (Separate for each camera)

## Used environment and libraries

PTZControl is a standalone Windows executable. No installation is required.

I currently develop this program in C++ using Visual Studio 2026 Community Edition.
The program uses MFC and ATL. No additional software is used.

### Code origins
It wasn't easy to get code that shows how to control a PTZ camera. 
Finally I contacted Logitech and I received a download link to the `Logitech Collaboration Software Reference Kit` (Logitech CSRK).
I found some Lync remote control code in it, that gave me some hints and the GUIDs and usage for the Logitech camera interface.

## History

Streaming our church services became important during the COVID-19 pandemic, so we bought a Logitech PTZ Pro 2. The camera was mounted behind and above the video technician, who had to turn around to aim the remote. That was awkward and made precise adjustments difficult. The Logitech software that came with the camera did not meet our needs either, so I wrote PTZControl.

A few months later, we bought a second camera, and I extended PTZControl to control both. In February 2022, I published the project on GitHub. Over time, I added support for the Logitech Rally and other Logitech cameras, including older PTZ Pro models in October 2022. [Early releases](https://github.com/xMRi/PTZControl/releases)

In December 2022, PTZControl gained support for a third camera and for the ConferenceCam CC3000e. Support for the Logi Group Camera followed in June 2025. [December 2022 release](https://github.com/xMRi/PTZControl/releases/tag/v.2.3.0.40) and [June 2025 release](https://github.com/xMRi/PTZControl/releases/tag/v2.3.2.42).

In June 2026, I added command-line support for moving and zooming the cameras. [Release 3.0.1.46](https://github.com/xMRi/PTZControl/releases/tag/v3.0.1.46).

In November 2026, I made the control window resizable. The buttons and their icons scale proportionally as the window changes size. [November 2026 release](https://github.com/xMRi/PTZControl/releases/tag/v4.0.0.47)
