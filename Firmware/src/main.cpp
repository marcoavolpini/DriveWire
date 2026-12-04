#include <Arduino.h> 

#include <motors.h>
#include <sensors.h>
#include <serial_interface.h>
#include <drivewire_state.h>
#include <web.h>

// including FreeRTOS libraries
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>

DriveWireState sensorData;
DriveWireState motorData;
DriveWireState wifiData;
DriveWireState faultState;

// initializing a queue handle for the sensor task that holds a snapshot of sensor telemetry
QueueHandle_t sensorQueue = nullptr;
// same for motor task
QueueHandle_t motorCommandQueue = nullptr;

QueueHandle_t boostQueue = nullptr;

// declaring sensorTask
void sensorTask(void* parameter);
// same for motor task
void motorTask(void* parameter);
// same for fault task
void faultTask(void* parameter);


void setup(){
  Serial.begin(115200);
  delay(1000);

  Serial.println("DriveWire I2C Firmware Starting...");

  initializeMotors();
  coastMotors(motorData);



  if (initializeSensors(sensorData)) {Serial.println("Sensors Initialized...");}
  else { Serial.println(sensorData.ina219Online); Serial.println(sensorData.tofOnline);}



  // gonna create the queue and assign it to the handle initialized globally
  sensorQueue = xQueueCreate(1, sizeof(DriveWireState));
  // same with the motor queue
  motorCommandQueue = xQueueCreate(1, sizeof(MotorCommand));
  // and a new boost queue
  boostQueue = xQueueCreate(1, sizeof(bool));


  if (sensorQueue == nullptr || motorCommandQueue == nullptr || boostQueue == nullptr) {
    Serial.println("Failed to create sensor queue, motor queue or boost queue");

    Serial.println("The program will not run");
    for ( ; ; ) {
      vTaskDelay(pdMS_TO_TICKS(1000));
    }


  }

  // creating the sensor task
  BaseType_t taskResult = xTaskCreate(
    sensorTask, 
    "sensorTask", 
    4096, 
    &sensorData, 
    1, 
    nullptr
  );


  // checking for successful sensor task creation
  if (taskResult != pdPASS) {
    Serial.println("Failed to create sensor task.");

    Serial.println("The program will not run");
    for ( ; ; ) {
      vTaskDelay(pdMS_TO_TICKS(1000));
    }
  }

  taskResult = xTaskCreate(
    motorTask,
    "motorTask",
    4096,
    &motorData,
    1,
    nullptr
  );

  if (taskResult != pdPASS) {
    Serial.println("Failed to create motor task.");
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
  }


  // creating the fault task
  BaseType_t faultTaskResult = xTaskCreate(
    faultTask, 
    "faultTask", 
    4096, 
    &faultState, 
    1, 
    nullptr
  );


  // checking for successful fault task creation
  if (faultTaskResult != pdPASS) {
    Serial.println("Failed to create fault task.");

    Serial.println("The program will not run");
    for ( ; ; ) {
      vTaskDelay(pdMS_TO_TICKS(1000));
    }
  }  


  // new wifi stuff

  setup_wifi(&wifiData, motorCommandQueue, boostQueue);

  Serial.print("Connected to: ");
  Serial.println(wifiData.ssid);

  Serial.print("IP Address: ");
  Serial.println(IPAddress(wifiData.IPaddress));

  if (wifiData.MDNSresponded) {
    Serial.println("MDNS responder started.");
  }


  // actually initializeMotors is a void function so we can't currently check if successful

  Serial.println("Program starting...");
}

void loop() {

  DriveWireState receivedState;

  if (xQueueReceive(sensorQueue, &receivedState, 0) == pdTRUE) {
    
    Serial.print(millis()/1000.0);
    Serial.print(",");
    Serial.print(receivedState.batteryVoltageV);
    Serial.print(",");
    Serial.print(receivedState.currentMa);
    Serial.print(",");
    Serial.print(receivedState.distanceMm);
    Serial.print(",");
    Serial.print(receivedState.leftMotorTemp);
    Serial.print(",");
    Serial.println(receivedState.rightMotorTemp);


    // hands off data to web dashboard
    updateWebTelemetry(receivedState);
    
    
    
    /*
    Serial.print("Battery voltage: ");
    Serial.print(receivedState.batteryVoltageV);
    Serial.println(" V");  

    Serial.print("Battery current: ");
    Serial.print(receivedState.currentMa);
    Serial.println(" mA");

    Serial.print("Distance in front: ");
    Serial.print(receivedState.distanceMm);
    Serial.println(" mm");    
    */
  }

  /*
  static const unsigned long testStart = millis();
  static unsigned long lastCommandTime = 0;

  const unsigned long now = millis();
  const unsigned long elapsed = now - testStart;


  if (now - lastCommandTime >= 100) {

    MotorCommand command;
    command.leftPwm = 255;
    command.rightPwm = 255;

    xQueueOverwrite(motorCommandQueue, &command);
    lastCommandTime = now;

    
  }
  */
  static char cmdBuffer[13];
  static int cmdBufferIndex = 0;
  static bool cmdComplete = false;
  static bool invalidLength = false;

  if (Serial.available()) {

    while (Serial.available()) {
      cmdBuffer[cmdBufferIndex] = static_cast<char>(Serial.read());
      if (cmdBuffer[cmdBufferIndex] == '\n') {
        cmdComplete = true;
        cmdBuffer[cmdBufferIndex] = '\0';
        break;
      }
      cmdBufferIndex++;
      if (cmdBufferIndex > 12) {
        invalidLength = true;
        cmdBufferIndex %= 13;
      }
    }
  }
  int leftPWM = 0;
  int rightPWM = 0;

  bool accepted = false;
  if (cmdComplete) {
    if (!invalidLength && sscanf(cmdBuffer, "M,%d,%d", &leftPWM, &rightPWM) == 2){
      accepted = true;
      MotorCommand command;
      command.leftPwm = leftPWM;
      command.rightPwm = rightPWM;

      xQueueOverwrite(motorCommandQueue, &command);
      
    }
    Serial.println(accepted ? "OK": "ERR");
    cmdComplete = false;
    cmdBufferIndex = 0;
    invalidLength = false;
  }

  vTaskDelay(pdMS_TO_TICKS(10));


  // just a temporary web servicing line
  handle_web();
}

void sensorTask(void* parameter) {

  DriveWireState* sensorState = static_cast<DriveWireState*>(parameter);
    
  // making a TickType_t period
  // added pdMS_TO_TICKS to be sure 0.1s period
  const TickType_t sensorPeriod = pdMS_TO_TICKS(100);

  TickType_t lastWakeTime = xTaskGetTickCount();

  for ( ; ; ) {

    refreshAllSensors(*sensorState);

    xQueueOverwrite(sensorQueue, sensorState);

    //set the task period
    xTaskDelayUntil(&lastWakeTime, sensorPeriod);
  }


}

void motorTask(void* parameter) {
    DriveWireState* motorState =
        static_cast<DriveWireState*>(parameter);

    MotorCommand command;
    const TickType_t commandTimeout = pdMS_TO_TICKS(500);

    bool boostRequest;
    

    for (;;) {

        if (xQueueReceive(motorCommandQueue,
                          &command,
                          commandTimeout) == pdTRUE) {
            
            command.boost = false;  // default if boost queue is empty
            xQueuePeek(boostQueue, &command.boost, 0);
            
            if (command.boost && !faultState.faultActive && sensorData.thermOnline) {  // do i need a volatile here? 
              boost(motorData, faultState, true);
            }
            if (!command.brake && !faultState.faultActive) {
              drive(*motorState, command.leftPwm, command.rightPwm);
              updateWebPWM(command);
            }
            else {
              brakeMotors(*motorState);
              MotorCommand brakeCmd;
              brakeCmd.brake = true;
              updateWebPWM(brakeCmd);
            }
            if (faultState.faultActive || !sensorData.thermOnline || !command.boost) {
              boost(motorData, faultState, false);
            }
            /*
            Serial.printf("Motor received: L=%d R=%d\n",
            command.leftPwm, command.rightPwm);
            */
        } else {
            coastMotors(*motorState);
            boost(motorData, faultState, false);
            MotorCommand coastCmd;
            coastCmd.leftPwm = 0;
            coastCmd.rightPwm = 0;
            updateWebPWM(coastCmd);
        }
    }
}


void faultTask(void* parameter) {

  DriveWireState* faultState = static_cast<DriveWireState*>(parameter);

  for ( ; ; ) {

    // temperature check
    if (sensorData.leftMotorTemp > 35 || sensorData.rightMotorTemp > 35) {
      faultState->faultActive = true;
      while(1){
        delay(100000);
      }
    }

    vTaskDelay(pdMS_TO_TICKS(100));
  }


}
