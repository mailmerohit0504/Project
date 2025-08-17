#include <Wire.h>                // Include the Wire library for I2C communication
#include <LSM6DSOSensor.h>       // Include the LSM6DSO sensor library

#define DEV_I2C Wire             // Use Wire (I2C) for Arduino Uno
#define SerialPort Serial        // Use Serial for communication with PC

#define INT_1 2                  // Define interrupt pin (using pin 2 for Arduino Uno)

LSM6DSOSensor accGyr(&DEV_I2C);  // Initialize the sensor with I2C

// Interrupt flag
volatile int mems_event = 0;

void INT1Event_cb();             // Interrupt callback function
void sendOrientation();          // Function to send orientation data

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);  // Initialize the built-in LED for feedback
  SerialPort.begin(115200);      // Initialize serial communication at 115200 baud

  DEV_I2C.begin();               // Start the I2C communication

  // Set up the interrupt pin and attach the callback function
  attachInterrupt(digitalPinToInterrupt(INT_1), INT1Event_cb, RISING);

  accGyr.begin();                // Initialize the LSM6DSO sensor
  accGyr.Enable_X();             // Enable accelerometer
  accGyr.Enable_6D_Orientation(LSM6DSO_INT1_PIN); // Enable 6D orientation detection
}

void loop() {
  if (mems_event) {
    mems_event = 0;              // Reset the interrupt flag

    LSM6DSO_Event_Status_t status;
    accGyr.Get_X_Event_Status(&status); // Get event status from sensor

    if (status.D6DOrientationStatus) {
      sendOrientation();
      // Blink the LED to indicate orientation change detection
      digitalWrite(LED_BUILTIN, HIGH);
      delay(100);
      digitalWrite(LED_BUILTIN, LOW);  
    }
  }
}

void INT1Event_cb() {
  mems_event = 1;                // Set the interrupt flag when event occurs
}

void sendOrientation() {
  uint8_t xl = 0;
  uint8_t xh = 0;
  uint8_t yl = 0;
  uint8_t yh = 0;
  uint8_t zl = 0;
  uint8_t zh = 0;

  accGyr.Get_6D_Orientation_XL(&xl);
  accGyr.Get_6D_Orientation_XH(&xh);
  accGyr.Get_6D_Orientation_YL(&yl);
  accGyr.Get_6D_Orientation_YH(&yh);
  accGyr.Get_6D_Orientation_ZL(&zl);
  accGyr.Get_6D_Orientation_ZH(&zh);

  // Print the orientation status as numeric values
  SerialPort.print("XL: ");
  SerialPort.print(xl);
  SerialPort.print(", XH: ");
  SerialPort.print(xh);
  SerialPort.print(", YL: ");
  SerialPort.print(yl);
  SerialPort.print(", YH: ");
  SerialPort.print(yh);
  SerialPort.print(", ZL: ");
  SerialPort.print(zl);
  SerialPort.print(", ZH: ");
  SerialPort.println(zh);
}
