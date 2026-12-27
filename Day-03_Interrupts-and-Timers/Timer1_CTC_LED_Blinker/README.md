 Timer1 CTC Mode: Interrupt-Based LED Blinker



 1. Objective



Configure the 16-bit Timer1 peripheral of the ATmega328P microcontroller in Clear Timer on Compare Match (CTC) mode to generate periodic interrupts.



The onboard LED is toggled every 500 ms using Timer1 interrupts, without using the Arduino `delay()` function.



 Concepts demonstrated

- Hardware timer configuration

- Register-level programming

- Prescaler configuration

- CTC mode operation

- Timer Compare Match interrupts

- Interrupt Service Routines (ISR)



 2. Hardware Requirements



| Component | Quantity |

|---|---:|

| Arduino Uno (ATmega328P) | 1 |

| USB cable | 1 |

| Computer with Arduino IDE | 1 |



LED: Built-in LED connected to digital pin D13.



No external components are required.



3. Timer1 Register Configuration



Timer1 is a 16-bit hardware timer available in the ATmega328P microcontroller.



| Register | Function |

|---|---|

| `TCCR1A` | Timer1 control register A |

| `TCCR1B` | Timer1 control register B |

| `TCNT1` | Timer1 counter register |

| `OCR1A` | Output Compare Register A |

| `TIMSK1` | Timer1 interrupt mask register |



 3.1 Reset Timer1 configuration



```cpp

TCCR1A = 0;

TCCR1B = 0;

TCNT1 = 0;

```



Resets the timer control registers and counter.



 3.2 Enable CTC mode



```cpp

TCCR1B |= (1 << WGM12);

```



Setting `WGM12` enables Clear Timer on Compare Match (CTC) mode.



 3.3 Configure prescaler



```cpp

TCCR1B |= (1 << CS11) | (1 << CS10);

```



Sets the Timer1 prescaler to 64.



 3.4 Set compare-match value



```cpp

OCR1A = 499;

```



The timer generates a compare-match event when the counter reaches 499.



 3.5 Enable Timer1 Compare Match A interrupt



```cpp

TIMSK1 |= (1 << OCIE1A);

```



Enables the Timer1 Compare Match A interrupt.



 3.6 Enable global interrupts



```cpp

sei();

```



Enables global interrupts so that the configured ISR can execute.



 4. Timing Calculations



 Given parameters



| Parameter | Value |

|---|---:|

| CPU clock frequency | 16 MHz |

| Prescaler | 64 |

| Timer resolution | 16-bit |

| Compare register (OCR1A) | 499 |

| Interrupts per LED toggle | 250 |



 Step 1: Calculate timer frequency



  Formula:



`Timer frequency = CPU frequency / Prescaler`



 Calculation:



`16,000,000 / 64 = 250,000 Hz`



Therefore, the timer frequency is \*\*250 kHz\*\*.



 Step 2: Calculate timer tick duration



   Formula:



`Timer tick duration = 1 / Timer frequency`



   Calculation:



`1 / 250,000 = 0.000004 seconds`



Therefore, each timer tick takes \*\*4 microseconds (4 µs)\*\*.



Step 3: Calculate compare-match interval



In CTC mode:



`Interrupt interval = (OCR1A + 1) × Timer tick duration`



Substituting the values:



`= (499 + 1) × 4 µs`



`= 500 × 4 µs`



Interrupt interval = 2 ms



 Step 4: Calculate LED toggle interval



The LED toggles after every 250 interrupts.



  Formula:



`LED toggle interval = Number of interrupts × Interrupt interval`



  Calculation:



`= 250 × 2 ms`



  LED toggle interval = 500 ms



 Final timing results



| Parameter | Calculated value |

|---|---:|

| Timer frequency | 250 kHz |

| Timer tick duration | 4 µs |

| Interrupt interval | 2 ms |

| LED toggle interval | 500 ms |

| LED ON duration | 500 ms |

| LED OFF duration | 500 ms |

| Complete ON-OFF cycle | 1 second |

| Blinking frequency | 1 Hz |



 5. Complete Arduino Source Code



```cpp

const int ledPin = LED\_BUILTIN;



volatile uint16\_t interruptCount = 0;

volatile bool toggleFlag = false;



void setup()

{

   pinMode(ledPin, OUTPUT);



  cli();



  TCCR1A = 0;

   TCCR1B = 0;



  TCNT1 = 0;

   OCR1A = 499;



   // Enable CTC mode

   TCCR1B |= (1 << WGM12);



   // Set prescaler to 64

   TCCR1B |= (1 << CS11) | (1 << CS10);



  // Enable Timer1 Compare Match A interrupt

  TIMSK1 |= (1 << OCIE1A);



   sei();

}



ISR(TIMER1\_COMPA\_vect)

{

   interruptCount++;



   if (interruptCount >= 250)

  {

      interruptCount = 0;

       toggleFlag = true;

   }

}



void loop()

{

   noInterrupts();

   bool shouldToggle = toggleFlag;

   toggleFlag = false;

   interrupts();



   if (shouldToggle)

  {

       digitalWrite(ledPin, !digitalRead(ledPin));

  }

}

```



 6. Working Principle



1\. Timer1 is configured in CTC mode with a prescaler of 64.

2\. A Compare Match A interrupt is generated every 2 ms.

3\. The ISR increments the interrupt counter.

4\. After 250 interrupts, a flag is set.

5\. The main loop detects the flag and toggles the onboard LED.

6\. The process repeats continuously, producing a 500 ms ON and 500 ms OFF blinking cycle.



The ISR performs minimal processing, while LED control is handled in the main loop.



7. Expected Result



The onboard LED (D13) blinks continuously with:



- ON duration: 500 ms

- OFF duration: 500 ms

- Complete blinking cycle: 1 second

- Blinking frequency: 1 Hz



\*\*Hardware testing:\*\* Successfully uploaded and tested on an Arduino Uno.



 8. Learning Outcomes



Through this experiment, I gained practical experience with:



- ATmega328P Timer1 peripheral

- 16-bit hardware timer configuration

- CTC mode and prescaler selection

- Register-level bit manipulation

- Compare Match A interrupts

- Interrupt Service Routine implementation

- Non-blocking periodic event generation



 9. Future Improvements



- Implement a digital stopwatch using Timer1.

- Develop a hardware-based event counter.

- Measure external pulse frequency.

- Integrate timer interrupts with sensor acquisition and embedded control applications.







 Project Information



| Field | Details |

|---|---|

| Platform | Arduino Uno |

| Microcontroller | ATmega328P |

| Programming Language | Embedded C/C++ |

| Development Environment | Arduino IDE |

| Experiment | Timer1 CTC Mode and Interrupt-Based Timing |

