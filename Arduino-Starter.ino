#define TEAM_NUMBER 7
#ifndef TEAM_NUMBER 
#error "Define your team number with `#define TEAM_NUMBER 12345` at the top of the file."
#elif TEAM_NUMBER < 1 || 40 < TEAM_NUMBER
#error "Team number must be within 1 and 40"
#endif

#include <vector>

const int BLACK = 1500;
const int LED_PIN = LED_BUILTIN;
const std::vector<float> WEIGHT = {4, 1, -1, -4};
const int FORWARD = 1; // when backward (-1), we should revert the direction.
bool AUTO = false;
float testErr = 0.0;   
unsigned long lastBlink = 0;
unsigned long lastToggle = 0;
bool ledState = false;
int angle1 = 180;
int angle2 = 0;
int angle3 = 15;
int angle4 = 180;
const float ULTRASTRAIGHT = 30;
float stable = 0;
const float ULTRASTOP = 4.5;
const int DELAY = 10;



void setup()
{
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("=== Ready: Type a number to test turn(err) ===");
  RR_setServo1(160);
  RR_setServo2(angle2);
  RR_setServo3(angle3);
  RR_setServo4(angle4);
}

void turn(float err)
{
  err = FORWARD * err; 
  
  float baseSpeed = 0.3;
  // if (err > -3 || err < -2){
  //   baseSpeed = 0.1;
  // }
  float turnGain  = 0.25;    
  float leftSpeed  = FORWARD * baseSpeed;
  float rightSpeed = FORWARD * baseSpeed;

  leftSpeed = leftSpeed - err * turnGain;  
  rightSpeed = rightSpeed + err * turnGain;

  if(FORWARD){
    RR_setMotor2(-rightSpeed);  
    RR_setMotor1(leftSpeed);
  }
  else{
    RR_setMotor2(-rightSpeed);  
    RR_setMotor1(leftSpeed);
  }


  Serial.print("err=");
  Serial.print(err);
  Serial.print("  L=");
  Serial.print(leftSpeed);
  Serial.print("  R=");
  Serial.println(rightSpeed);
}

int temp = 0;


void loop()
{
  bool btnLB = RR_buttonLB();
  unsigned long now = millis();
  if (btnLB && now - lastToggle >= 30) { 
      AUTO = !AUTO;
      lastToggle = now; // 防止重複觸發
    }
  if (!AUTO){
    bool btnB = RR_buttonB();
    bool btnA = RR_buttonA();
    bool btnX = RR_buttonX();
    bool btnY = RR_buttonY();
    float rightY = RR_axisRY();
    float leftX = RR_axisLX()/2;
    if (btnA)
    {
      if (angle3 > 20)
        angle3 -= 5;        
      if (angle4 < 180)
        angle4 += 5;  
      
    }
    else if (btnB)
    {
      if (angle3 < 140)
        angle3 += 5;        
      if (angle4 > 60)
        angle4 -= 5;        
    }

    if (btnX) {
      if (angle2 < 110)
        angle2 += 5;         
    }
    else if (btnY) {
      if (angle2 > 0)
        angle2 -= 5;
    }
    RR_setServo2(angle2);
    RR_setServo3(angle3);
    RR_setServo4(angle4);  
    RR_setMotor1(-1 * (rightY - leftX)); // Motor 1 should always invert
    RR_setMotor2((rightY + leftX));
    if (now - lastBlink >= 30) { 
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState ? HIGH : LOW);
      lastBlink = now;
    }
    digitalWrite(LED_PIN, LOW);
    delay(20);
  }else{
    int sensors[6];
    RR_getLineSensors(sensors);

    float error = 0;
    Serial.println("Activation: ");
    for (int i = 0; i < 4; ++i)
    {
      int activation = sensors[i] < BLACK; // seen black in the sensor
      error += WEIGHT[i] * activation;
      Serial.print(activation);
      Serial.print(" ");
    }
    Serial.println(" ");

    Serial.print("Auto Error: ");
    Serial.println(error);
    Serial.print("Ultrasonic=");
    float ultra = RR_getUltrasonic();
    Serial.print(ultra);
    Serial.print(" ;; ");
    
    
    if (stable > 1){ // we have calibrated, dont turn.
      error = 0;
      RR_setServo1(100);
    }
    
    if (error == 0){ // in the last part
      stable += 1/DELAY;      
    }else{ // was a mistake, dont accumulate
      stable = 0;
    }

    
    
    if(ultra > ULTRASTOP || ultra == 0){
      turn(error);
    }else{
      // put down the stick
      RR_setServo1(0);
      RR_setServo1(60);
    }
    delay(DELAY);
  }

  

  // === 按 A 鍵切換自動模式 ===
  // bool btnA = RR_buttonA();
  // if (btnA) {
  //   AUTO = !AUTO;
  //   delay(200); // 防止重複觸發
  // }

  // // === 手動測試模式 ===
  // if (!AUTO) {
  //   // if (Serial.available() > 0) {
  //   //   testErr = Serial.parseFloat(); // 從序列埠讀取你輸入的數字
  //   //   Serial.print("Testing err = ");
  //   //   Serial.println(testErr);
  //   //   turn(testErr); 
  //   // }
  //   unsigned long now = millis();
  //   if (now - lastBlink >= 30) { 
  //     ledState = !ledState;
  //     digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  //     lastBlink = now;
  //   }
  //   digitalWrite(LED_PIN, LOW);
  //   float rightY = RR_axisRY();
  //   float leftX = RR_axisLX()/4;
  //   RR_setMotor1(-1 * (rightY - leftX)); // Motor 1 should always invert
  //   RR_setMotor2((rightY + leftX));
  //   delay(20);
  //   return;
  // }

  // // === 自動模式（用感測器） ===
  // int sensors[6];
  // RR_getLineSensors(sensors);

  // float error = 0;
  // for (int i = 0; i < 4; ++i)
  // {
  //   int activation = sensors[i] < BLACK;
  //   error += WEIGHT[i] * activation;
  // }
  // Serial.print("Auto Error: ");
  // Serial.println(error);
  // Serial.print("Ultrasonic=");
  // Serial.print(RR_getUltrasonic());
  // Serial.print(" ;; ");
  // turn(error);
  // delay(20);
}

