\# Non-Blocking Multi-Mode LED Controller Using Arduino Uno



\## 1. Project Overview



Developed a multi-mode LED controller using Arduino Uno to demonstrate fundamental embedded systems programming concepts. The system uses two push buttons to select and execute different LED operating patterns.



The controller implements non-blocking execution using the `millis()` function, allowing button inputs to be monitored and processed while LED sequences are running.



\## 2. Project Objectives



\- Implement digital input and output interfacing.

\- Develop button-based mode selection and execution.

\- Design multiple LED operating patterns.

\- Implement non-blocking execution using `millis()`.

\- Understand state-based programming and event handling.

\- Improve code modularity and reusability.



\## 3. Hardware Components



\- Arduino Uno

\- Two external LEDs (Red and Blue)

\- Arduino Uno built-in LED

\- Two push buttons

\- Current-limiting resistors

\- Breadboard and jumper wires



\## 4. Pin Configuration



| Component | Arduino Pin |

|---|---|

| Button 1 | Digital Pin 2 |

| Button 2 | Digital Pin 3 |

| Red LED | Digital Pin 11 |

| Blue LED | Digital Pin 12 |

| Built-in LED | Digital Pin 13 |



\## 5. Operating Modes



The controller supports three operating modes:



1\. \*\*Sequential Blinking:\*\* LEDs illuminate sequentially with predefined time intervals.

2\. \*\*All LEDs ON:\*\* All three LEDs are activated simultaneously.

3\. \*\*Alternating Blinking:\*\* LEDs operate in alternating groups to generate a blinking pattern.



\## 6. Technical Implementation



The project incorporates the following embedded programming concepts:



\- \*\*Non-blocking execution:\*\* Implemented using `millis()` instead of blocking `delay()` functions.

\- \*\*State-machine programming:\*\* Used to manage operating modes and LED states.

\- \*\*Button edge detection:\*\* Detects button press events for responsive input handling.

\- \*\*Software debouncing:\*\* Reduces unintended multiple detections caused by mechanical button switching.

\- \*\*Modular programming:\*\* Uses functions to organize individual operating modes.

\- \*\*Arrays and loops:\*\* Simplifies LED and button pin management.

\- \*\*Timer-based event handling:\*\* Manages LED transitions based on elapsed time.



\## 7. Software and Development Environment



\- Arduino IDE

\- Arduino Uno

\- Embedded C/C++ programming



\## 8. Learning Outcomes



\- Developed practical experience with microcontroller GPIO interfacing.

\- Understood blocking and non-blocking program execution.

\- Implemented responsive input handling during ongoing operations.

\- Applied state-machine concepts to embedded applications.

\- Improved programming skills through functions, arrays, loops, and event-driven logic.

\- Gained hands-on experience in developing and testing embedded applications on physical hardware.



\## 9. Project Status



\*\*Completed and successfully tested on physical Arduino Uno hardware.\*\*

