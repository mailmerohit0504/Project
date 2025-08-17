#include <Wire.h>
#include <LSM6DSOSensor.h>

#define SerialPort Serial

LSM6DSOSensor accGyr(&Wire); // Initialize the sensor object

// Variables to store initial (zero) values
float initialAccel[3] = {0.0, 0.0, 0.0};
float initialGyro[3] = {0.0, 0.0, 0.0};

void setup() {
  // Initialize serial communication
  SerialPort.begin(115200);
  
  // Initialize I2C communication
  Wire.begin();

  // Initialize the LSM6DSO sensor
  accGyr.begin();
  accGyr.Enable_X(); // Enable accelerometer
  accGyr.Enable_G(); // Enable gyroscope

  // Calibrate by reading initial values
  calibrateSensor();
}

void loop() {
  float accel[3] = {0.0, 0.0, 0.0}; // Array to store X, Y, Z acceleration values
  float gyro[3] = {0.0, 0.0, 0.0};  // Array to store X, Y, Z gyro values

  // Get acceleration data from the sensor
  int32_t accelRaw[3] = {0};
  accGyr.Get_X_Axes(accelRaw);
  
  // Convert raw data from mg to m/s²
  accel[0] = (accelRaw[0] * 0.001 * 9.81) - initialAccel[0];
  accel[1] = (accelRaw[1] * 0.001 * 9.81) - initialAccel[1];
  accel[2] = (accelRaw[2] * 0.001 * 9.81) - initialAccel[2];
  
  // Get gyroscope data from the sensor
  int32_t gyroRaw[3] = {0};
  accGyr.Get_G_Axes(gyroRaw);
  
  // Convert raw data from mdps to rad/s
  gyro[0] = (gyroRaw[0] * 0.001 * (3.14159265359 / 180.0)) - initialGyro[0];
  gyro[1] = (gyroRaw[1] * 0.001 * (3.14159265359 / 180.0)) - initialGyro[1];
  gyro[2] = (gyroRaw[2] * 0.001 * (3.14159265359 / 180.0)) - initialGyro[2];
  
  // Print the relative acceleration and gyroscope values
  SerialPort.print("Acceleration X: ");
  SerialPort.print(accel[0], 2);
  SerialPort.print(" m/s², Y: ");
  SerialPort.print(accel[1], 2);
  SerialPort.print(" m/s², Z: ");
  SerialPort.print(accel[2], 2);
  SerialPort.print(" m/s²");
  
  SerialPort.print("Gyroscope X: ");
  SerialPort.print(gyro[0], 2);
  SerialPort.print(" rad/s, Y: ");
  SerialPort.print(gyro[1], 2);
  SerialPort.print(" rad/s, Z: ");
  SerialPort.print(gyro[2], 2);
  SerialPort.println(" rad/s");

  delay(10); // Delay for readability
}

void calibrateSensor() {
  // Read initial values for calibration
  int32_t accelRaw[3] = {0};
  int32_t gyroRaw[3] = {0};
  
  accGyr.Get_X_Axes(accelRaw);
  accGyr.Get_G_Axes(gyroRaw);
  
  // Convert raw data to m/s² and rad/s
  initialAccel[0] = accelRaw[0] * 0.001 * 9.81;
  initialAccel[1] = accelRaw[1] * 0.001 * 9.81;
  initialAccel[2] = accelRaw[2] * 0.001 * 9.81;
  
  initialGyro[0] = gyroRaw[0] * 0.001 * (3.14159265359 / 180.0);
  initialGyro[1] = gyroRaw[1] * 0.001 * (3.14159265359 / 180.0);
  initialGyro[2] = gyroRaw[2] * 0.001 * (3.14159265359 / 180.0);
  
  // Optionally, wait for a short period to ensure stability
  delay(1);
}
