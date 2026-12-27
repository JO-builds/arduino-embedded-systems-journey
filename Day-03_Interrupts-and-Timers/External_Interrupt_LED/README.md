  External Interrupt-Based LED Controller | Arduino Uno

   1. Objective

To implement an external interrupt-based LED controller using the ATmega328P microcontroller.

The objective is to detect a push-button press using an external hardware interrupt and toggle the onboard LED without continuously polling the button.

This experiment demonstrates:
- External interrupt configuration.
- Interrupt Service Routine (ISR) implementation.
- Interrupt trigger modes.
- `volatile` variables and interrupt flags.
- Button debouncing.
- Non-blocking event handling.

   2. Hardware Requirements

| Component | Quantity |
|---|---:|
| Arduino Uno (ATmega328P) | 1 |
| Push button | 1 |
| USB cable | 1 |
| Computer with Arduino IDE | 1 |

**LED used:** Built-in LED connected to digital pin D13.

No external LED or resistor is required.

  3. Circuit Connections

| Component | Arduino Pin |
|---|---|
| Push button terminal 1 | D2 |
| Push button terminal 2 | GND |
| Built-in LED | D13 |

The button is configured using the internal pull-up resistor.

```cpp
pinMode(buttonPin, INPUT_PULLUP);
```

Therefore:
- Button released: HIGH
- Button pressed: LOW

Since the button produces a HIGH-to-LOW transition when pressed, the `FALLING` interrupt trigger is used.

   4. External Interrupt Configuration

The ATmega328P supports two external hardware interrupts:

| Interrupt | Arduino Pin |
|---|---|
| INT0 | D2 |
| INT1 | D3 |

The experiment uses INT0 on digital pin D2.

### Attach the interrupt

```cpp
attachInterrupt(
    digitalPinToInterrupt(buttonPin),
    buttonISR,
    FALLING
);
```

  Parameters:  

| Parameter | Purpose |
|---|---|
| `digitalPinToInterrupt(buttonPin)` | Selects the external interrupt |
| `buttonISR` | Function executed when the interrupt occurs |
| `FALLING` | Triggers on a HIGH-to-LOW transition |

    Interrupt trigger modes

| Mode | Description |
|---|---|
| `RISING` | LOW-to-HIGH transition |
| `FALLING` | HIGH-to-LOW transition |
| `CHANGE` | Any logic-level transition |
| `LOW` | Interrupt remains triggered while the pin is LOW |

   5. Interrupt Service Routine (ISR)

An ISR is a special function executed when a configured interrupt event occurs.

The ISR should execute quickly and should not contain blocking operations such as `delay()` or serial printing.

For this experiment, the ISR sets a flag to notify the main program that a button press has occurred.

```cpp
volatile bool buttonPressed = false;

void buttonISR()
{
    buttonPressed = true;
}
```

The `volatile` keyword tells the compiler that the variable can change unexpectedly outside the normal program flow.

The actual LED operation is performed inside `loop()`.

   6. Button Debouncing

Mechanical push buttons can produce multiple rapid electrical transitions during a single press. This phenomenon is known as switch bouncing.

To reduce unwanted repeated interrupts, a time-based debounce mechanism is implemented using `micros()`.

    Debounce configuration

```cpp
volatile unsigned long lastInterruptTime = 0;

const unsigned long debounceTime = 50000; // 50 ms
```

    Debounced ISR

```cpp
void buttonISR()
{
    unsigned long currentTime = micros();

    if (currentTime - lastInterruptTime >= debounceTime)
    {
        buttonPressed = true;
        lastInterruptTime = currentTime;
    }
}
```

The ISR accepts an interrupt only when at least 50 ms have elapsed since the previously accepted interrupt.

**Note:** This is a simple time-based software debounce implementation for learning purposes.

   7. Complete Arduino Source Code

```cpp
const int buttonPin = 2;
const int ledPin = LED_BUILTIN;

volatile bool buttonPressed = false;
volatile unsigned long lastInterruptTime = 0;

const unsigned long debounceTime = 50000; // 50 ms

void buttonISR()
{
    unsigned long currentTime = micros();

    if (currentTime - lastInterruptTime >= debounceTime)
    {
        buttonPressed = true;
        lastInterruptTime = currentTime;
    }
}

void setup()
{
    pinMode(buttonPin, INPUT_PULLUP);
    pinMode(ledPin, OUTPUT);

    attachInterrupt(
        digitalPinToInterrupt(buttonPin),
        buttonISR,
        FALLING
    );
}

void loop()
{
    if (buttonPressed)
    {
        noInterrupts();
        buttonPressed = false;
        interrupts();

        digitalWrite(ledPin, !digitalRead(ledPin));
    }
}
```

   8. Working Principle

1. The push button is connected between D2 and GND.
2. The internal pull-up resistor keeps the input HIGH when the button is released.
3. Pressing the button produces a HIGH-to-LOW transition.
4. The falling-edge interrupt triggers the ISR.
5. The ISR checks the elapsed time using `micros()` to reject rapid repeated triggers.
6. If the interrupt is accepted, the ISR sets `buttonPressed` to TRUE.
7. The main loop detects the flag and toggles the onboard LED.
8. The flag is cleared safely before the next event is processed.

This approach allows the microcontroller to respond to external events without continuously polling the button.

   9. Expected Result

- Pressing the push button toggles the onboard LED.
- Releasing the button does not change the LED state.
- Rapid unwanted transitions caused by button bouncing are filtered using the debounce interval.

**Hardware testing:** Successfully uploaded and tested on an Arduino Uno.

   10. Learning Outcomes

Through this experiment, I gained practical experience with:

- ATmega328P external interrupt functionality.
- Interrupt configuration using `attachInterrupt()`.
- Falling-edge interrupt triggering.
- Interrupt Service Routine implementation.
- Shared variables and the `volatile` keyword.
- Software-based button debouncing.
- `micros()` for elapsed-time measurement.
- Safe flag handling between ISR and main loop.
- Event-driven embedded programming.

   11. Future Improvements

- Implement stable-state debouncing in the main loop.
- Extend the controller to multiple interrupt-driven inputs.
- Build an interrupt-based event counter.
- Integrate external interrupts with hardware timers.
- Develop an event-driven sensor monitoring system.

---

    Project Information

| Field | Details |
|---|---|
| Platform | Arduino Uno |
| Microcontroller | ATmega328P |
| Programming Language | Embedded C/C++ |
| Development Environment | Arduino IDE |
| Interrupt Used | External Interrupt INT0 |
| Arduino Pin | D2 |
| Trigger Mode | FALLING |
| Debounce Interval | 50 ms |
| Experiment | External Interrupt-Based LED Controller |