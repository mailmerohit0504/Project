#include <Wire.h>                // Include the Wire library for I2C communication
#include <LSM6DSOSensor.h>       // Include the LSM6DSO sensor library

#define DEV_I2C Wire             // Use Wire (I2C) for Arduino Uno
#define SerialPort Serial        // Use Serial for communication with PC

#define INT_1 2                  // Define interrupt pin (using pin 2 for Arduino Uno)

LSM6DSOSensor accGyr(&DEV_I2C);  // Initialize the sensor with I2C

// Interrupt flag
volatile int mems_event = 0;

char report[256];

void INT1Event_cb();             // Interrupt callback function

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);  // Initialize the built-in LED for feedback
  SerialPort.begin(115200);      // Initialize serial communication at 115200 baud

  DEV_I2C.begin();               // Start the I2C communication

  // Set up the interrupt pin and attach the callback function
  attachInterrupt(digitalPinToInterrupt(INT_1), INT1Event_cb, RISING);

  accGyr.begin();                // Initialize the LSM6DSO sensor
  accGyr.Enable_X();             // Enable accelerometer
  accGyr.Enable_Tilt_Detection(LSM6DSO_INT1_PIN); // Enable tilt detection
}

void loop() {
  if (mems_event) {
    mems_event = 0;              // Reset the interrupt flag

    LSM6DSO_Event_Status_t status;
    accGyr.Get_X_Event_Status(&status); // Get event status from sensor

    if (status.TiltStatus) {
      digitalWrite(LED_BUILTIN, HIGH);  // Blink the LED to indicate tilt detection
      delay(100);
      digitalWrite(LED_BUILTIN, LOW);
      
      SerialPort.println("Tilt Detected!"); // Print message to Serial Monitor
    }
  }
}

void INT1Event_cb() {
  mems_event = 1;                // Set the interrupt flag when event occurs
}
