#include <Wire.h>
#include <LSM6DSOSensor.h>

#define SerialPort Serial

LSM6DSOSensor accGyr(&Wire); // Initialize the sensor object

void setup() {
  // Initialize serial communication
  SerialPort.begin(115200);
  
  // Initialize I2C communication
  Wire.begin();

  // Initialize the LSM6DSO sensor
  accGyr.begin();
  accGyr.Enable_X(); // Enable accelerometer
}

void loop() {
  int32_t accelerometer[3] = {0}; // Array to store X, Y, Z acceleration values

  // Get acceleration data from the sensor
  accGyr.Get_X_Axes(accelerometer);

  // Convert acceleration from mg to m/s²
  // 1 mg = 0.001 g
  // 1 g = 9.81 m/s²
  float ax_mps2 = accelerometer[0] * 0.001 * 9.81;
  float ay_mps2 = accelerometer[1] * 0.001 * 9.81;
  float az_mps2 = accelerometer[2] * 0.001 * 9.81;

  // Print the acceleration values in m/s² to the Serial Monitor
  SerialPort.print("Acceleration X: ");
  SerialPort.print(ax_mps2, 2); // Print with 2 decimal places
  SerialPort.print(" m/s², Y: ");
  SerialPort.print(ay_mps2, 2); // Print with 2 decimal places
  SerialPort.print(" m/s², Z: ");
  SerialPort.print(az_mps2, 2); // Print with 2 decimal places
  SerialPort.println(" m/s²");

  delay(500); // Delay for readability
}
