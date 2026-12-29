// Arduino IDE code: Uploaded to an Arduino Uno
// Uno reads values from both LDR's, calculates LDR value difference, and rotates the Servo in a 120 degree arc from 150 to 30 degree when difference crosses the threshold deadband.
#include <Servo.h>

#define LDR_LEFT_PIN   A0
#define LDR_RIGHT_PIN  A1
#define SERVO_PIN      9

Servo trackerServo;

// ---------------------
// Servo Settings
// ---------------------
int currentAngle = 90;
const int minAngle = 30;
const int maxAngle = 150;

// Stop ~15 degrees shy of the 30-degree lower limit when tilting right/downward
const int rightSoftStopAngle = 45;

// Extra decrement applied when moving downward past/at 90 degrees
const int post90DecrementBoost = 2;

// Percentage error threshold
const float thresholdPercent = 6.5f;

// Minimum combined LDR reading required to treat light as active/spotlight
const float minTotalLightThreshold = 1200.0f;

// Calibration offset to compensate if Left LDR consistently reads higher
// than Right LDR under balanced/sweep illumination
const float leftBiasOffset = 0.0f;

// Loop & step cadence (ms)
const int loopDelay = 20;
const unsigned long stepIntervalMs = 30;

// ---------------------
// Filtering Settings
// ---------------------
float leftFiltered = 0.0f;
float rightFiltered = 0.0f;
const float alpha = 0.85f;

// ---------------------
unsigned long lastPrintTime = 0;
unsigned long lastStepTime = 0;

void setup()
{
    Serial.begin(9600);

    currentAngle = constrain(currentAngle, rightSoftStopAngle, maxAngle);
    trackerServo.attach(SERVO_PIN);
    trackerServo.write(currentAngle);

    delay(1000);

    leftFiltered = (float)analogRead(LDR_LEFT_PIN);
    rightFiltered = (float)analogRead(LDR_RIGHT_PIN);

    Serial.println("Adaptive Solar Tracker Started");
}

void loop()
{
    int leftRaw = analogRead(LDR_LEFT_PIN);
    int rightRaw = analogRead(LDR_RIGHT_PIN);

    // Moving average / low-pass filter
    leftFiltered = alpha * leftFiltered + (1.0f - alpha) * (float)leftRaw;
    rightFiltered = alpha * rightFiltered + (1.0f - alpha) * (float)rightRaw;

    float adjustedLeft = max(0.0f, leftFiltered - leftBiasOffset);
    float totalLight = adjustedLeft + rightFiltered;
    float errorPercent = 0.0f;

    if (totalLight > 10.0f)
    {
        errorPercent = 100.0f * (adjustedLeft - rightFiltered) / totalLight;
    }

    // Base variable step size (1..2 deg)
    float clampedError = constrain(abs(errorPercent), 0.0f, 35.0f);
    int stepSize = (int)map((long)clampedError, 0L, 35L, 1L, 2L);
    stepSize = constrain(stepSize, 1, 2);

    bool hasSpotlightOrActiveLight = (totalLight >= minTotalLightThreshold);
    unsigned long now = millis();

    if (hasSpotlightOrActiveLight &&
        (abs(errorPercent) > thresholdPercent) &&
        (now - lastStepTime >= stepIntervalMs))
    {
        int nextAngle = currentAngle;

        if (errorPercent > 0.0f)
        {
            // Decrementing angle (e.g., 150 -> 90 -> 45): add extra boost at/below 90 deg
            int effectiveDecrement = stepSize;
            if (currentAngle <= 90)
            {
                effectiveDecrement += post90DecrementBoost;
            }
            nextAngle -= effectiveDecrement;
            nextAngle = constrain(nextAngle, rightSoftStopAngle, maxAngle);
        }
        else
        {
            // Incrementing angle back up toward maxAngle
            nextAngle += stepSize;
            nextAngle = constrain(nextAngle, minAngle, maxAngle);
        }

        if (nextAngle != currentAngle)
        {
            currentAngle = nextAngle;
            trackerServo.write(currentAngle);
            lastStepTime = now;
        }
    }

    if (now - lastPrintTime >= 200)
    {
        Serial.print("L:");
        Serial.print(adjustedLeft);

        Serial.print("  R:");
        Serial.print(rightFiltered);

        Serial.print("  Error%:");
        Serial.print(errorPercent);

        Serial.print("  Angle:");
        Serial.println(currentAngle);

        lastPrintTime = now;
    }

    delay(loopDelay);
}
