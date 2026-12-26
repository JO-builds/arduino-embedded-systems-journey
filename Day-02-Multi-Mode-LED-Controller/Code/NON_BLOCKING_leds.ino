
const int ledpin[3] = {11, 12, 13};
const int buttonpin[2] = {2, 3};

int previousbutton[2] = {HIGH, HIGH};

int currentMode = 1;
int activeMode = 0;
int previousActiveMode = 0;

// Sequential mode variables
int currentLED = 0;
bool ledState = LOW;
unsigned long previousTime = 0;

// Alternating mode variables
int alternatePhase = 1;
unsigned long alternatePreviousTime = 0;

// Button debounce variables
unsigned long lastButtonTime[2] = {0, 0};
const unsigned long debounceInterval = 50;

void setup()
{
    for (int j = 0; j < 2; j++)
    {
        pinMode(buttonpin[j], INPUT_PULLUP);
    }

    for (int i = 0; i < 3; i++)
    {
        pinMode(ledpin[i], OUTPUT);
        digitalWrite(ledpin[i], LOW);
    }
}

void loop()
{
    // 1. Read buttons and detect presses
    unsigned long currentTime = millis();

    for (int i = 0; i < 2; i++)
    {
        int currentbutton = digitalRead(buttonpin[i]);

        if (currentbutton == LOW &&
            previousbutton[i] == HIGH &&
            currentTime - lastButtonTime[i] >= debounceInterval)
        {
            lastButtonTime[i] = currentTime;

            if (i == 0)
            {
                currentMode++;

                if (currentMode > 3)
                {
                    currentMode = 1;
                }
            }

            if (i == 1)
            {
                activeMode = currentMode;
            }
        }

        previousbutton[i] = currentbutton;
    }

    // 2. Detect when a new mode starts
    if (activeMode != previousActiveMode)
    {
        // Turn all LEDs off before starting a new pattern
        allLEDsOff();

        if (activeMode == 1)
        {
            currentLED = 0;
            ledState = LOW;
            previousTime = millis();
        }

        else if (activeMode == 2)
        {
            allLEDsOn();
        }

        else if (activeMode == 3)
        {
            alternatePhase = 1;
            alternatePreviousTime = millis();
        }

        previousActiveMode = activeMode;
    }

    // 3. Continuously execute the active mode
    switch (activeMode)
    {
        case 1:
            sequentialBlink();
            break;

        case 2:
            allLEDsOn();
            break;

        case 3:
            alternatingBlink();
            break;
    }
}

// Sequential LED blinking
void sequentialBlink()
{
    unsigned long currentTime = millis();

    if (currentTime - previousTime >= 500)
    {
        previousTime = currentTime;

        ledState = !ledState;

        digitalWrite(ledpin[currentLED], ledState);

        if (ledState == LOW)
        {
            currentLED++;

            if (currentLED >= 3)
            {
                currentLED = 0;
            }
        }
    }
}

// All LEDs ON
void allLEDsOn()
{
    for (int i = 0; i < 3; i++)
    {
        digitalWrite(ledpin[i], HIGH);
    }
}

// Alternating LED blinking
void alternatingBlink()
{
    unsigned long currentTime = millis();

    if (currentTime - alternatePreviousTime >= 500)
    {
        alternatePreviousTime = currentTime;

        alternatePhase = !alternatePhase;

        if (alternatePhase == 0)
        {
            digitalWrite(ledpin[0], HIGH);
            digitalWrite(ledpin[2], HIGH);
            digitalWrite(ledpin[1], LOW);
        }
        else
        {
            digitalWrite(ledpin[0], LOW);
            digitalWrite(ledpin[2], LOW);
            digitalWrite(ledpin[1], HIGH);
        }
    }
}

// Turn all LEDs OFF
void allLEDsOff()
{
    for (int i = 0; i < 3; i++)
    {
        digitalWrite(ledpin[i], LOW);
    }
}
