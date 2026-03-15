/*
* icso Rocket Toy Bluetooth protocol control code. 
* Author: Maurice Tedder
* Compile with Arduino/Genuino Uno.
* 
* Changelog
* 04/25/2020 - Adopted robot controller code for Bluno.
*/
#include <Servo.h>
// #include <SoftwareSerial.h>
// #include <PololuMaestro.h>
// We need to use the 'raw' pin reading methods because timing is very important here
// and the digitalRead() procedure is slower!
#define AnalogInput_0 A0 //Sensors on Analog pin 0
#define AnalogInput_1 A1 //Sensors on Analog pin 1
#define AnalogInput_2 A2 //Sensors on Analog pin 2
#define AnalogInput_3 A3 //Sensors on Analog pin 3
//servo motors
// Servo servo3;  // create servo object to control a servo
Servo servo4;  // create servo object to control a servo
Servo servo5;  // create servo object to control a servo

// Define the RX and TX pins:
// RX pin is where the Arduino receives data.
// TX pin is where the Arduino transmits data.
// create a SoftwareSerial object using pin 2 to receive (RX) and
// pin 3 to transmit (TX). 
// SoftwareSerial maestroSerial(2, 3); // RX, TX

// MiniMaestro maestro(maestroSerial);

#define MOTOR_0 0
#define MOTOR_1 1
#define MOTOR_2 2

#define MOTOR_STOP_0 7000
#define MOTOR_STOP_1 6000
#define MOTOR_STOP_2 5500

#define RX_PIN D7
#define TX_PIN D6
#define BAUD 9600
#define DELAY1 4000

//Continous servo motor stop speed value
int STOP = 90;
int dig02 = 2;//D2
int dig03 = 3;//D3 or pwm
int dig04 = 4;//D4
int dig05 = 5;//D5  or pwm
//
char del;
int param1;
int param2; 

const int BUFFER_SIZE = 128;
char inputBuffer[BUFFER_SIZE];
uint8_t bufferIndex = 0;

void setup() {
  // put your setup code here, to run once:
 //Possible Baud rates
//  Serial.begin(300);
//  Serial.begin(1200);
//  Serial.begin(2400);
//  Serial.begin(4800);
//  Serial.begin(9600);
//  Serial.begin(14400);
  //Serial.begin(19200);//usb baud rate
//  Serial.begin(28800);
//  Serial.begin(38400);
//  Serial.begin(57600);  //Set Bluetooth Baud Rate (HC-05)
 //Set Bluetooth Baud Rate
  // Set the serial baud rate.
 
  Serial.begin(115200);//hardware serial

  // maestroSerial.begin(9600);
  // pinMode(dig02, OUTPUT);//D2
  //pinMode(dig03, OUTPUT);//D3 or pwm -COMMENT THIS LINE WHEN USING D03 AS SERVO OUTPUT!
  pinMode(dig02, OUTPUT);//D4
  pinMode(dig03, OUTPUT);//D5
  //Servos
  servo4.attach(dig04);  // attaches the servo on pin 3 to servo object - UNCOMMENT THIS LINE TO SET D03 AS SERVO OUTPUT!
  servo5.attach(dig05);  // attaches the servo on pin 5 to the servo object -COMMENT THIS LINE WHEN USING D05 AS DIGITAL OUTPUT!
 
  //stopAllServos();//initial motors
}
bool flag =true;
void loop() {
   // Read incoming serial data into buffer
  while (Serial.available() > 0 && bufferIndex < BUFFER_SIZE - 1) {
    char inChar = Serial.read();
    inputBuffer[bufferIndex++] = inChar;
    inputBuffer[bufferIndex] = '\0';
  }

  // Process all complete commands in buffer
  char* newlinePtr;
  while ((newlinePtr = strchr(inputBuffer, '\n')) != NULL) {
    *newlinePtr = '\0'; // Null-terminate the command
    processCommand(inputBuffer);

    // Shift remaining buffer contents left
    uint8_t remaining = bufferIndex - (newlinePtr - inputBuffer + 1);
    memmove(inputBuffer, newlinePtr + 1, remaining);
    bufferIndex = remaining;
    inputBuffer[bufferIndex] = '\0';
  }
// if(bufferIndex >= BUFFER_SIZE - 1){
// bufferIndex=0;
// }
}

void processCommand(const char* command) {
  if (isAlpha(command[0])) {
    char cmdType = command[0];
    int value1 = 0, value2 = 0;
    const char* commaPtr = strchr(command, ',');
    if (commaPtr) {
      value1 = atoi(command + 1);
      value2 = atoi(commaPtr + 1);
      // Example: print parsed values
      // Serial.print("Command: ");
      // Serial.print(cmdType);
      // Serial.print(", Value1: ");
      // Serial.print(value1);
      // Serial.print(", Value2: ");
      // Serial.println(value2);
      handleCommand(cmdType, value1, value2);
    }
  }
}

/*
  * Check for serial input and then process
  */
  // void processSerialInput(){
    
  //     while(Serial.available()){     

  //           int val = Serial.read();
  //           param1 = Serial.parseInt();    
  //           param2 = Serial.parseInt();
  //           del = Serial.read(); //consume end of line delimiter   
             
  //       if(val != -1)
  //       {          
  //         switch(val)
  //         {
  //           case 'e'://Servo 4
  //             servo4.write(constrain(param1, 0, 180));  
  //             // maestro.setTarget(MOTOR_0, MOTOR_STOP_0 + param1);
  //             break;
  //           case 'f'://Servo 5
  //             servo5.write(constrain(param1, 0, 180));  
  //             // maestro.setTarget(MOTOR_1, MOTOR_STOP_1 + param1);
  //             break;
  //           case 'g'://              
  //             // digitalWrite(dig05, param1);
  //             break;
  //           case 'h'://SW1            
  //             digitalWrite(dig02, param1);
  //             break;  
  //           case 'i'://SW2              
  //             digitalWrite(dig03, param1);
  //             break;                          
  //           case 'k'://D5
  //             //digitalWrite(dig05, param1);
  //             // digitalWrite(dig02, param1);
  //             break; 
  //           case 'l'://D4
  //             // digitalWrite(dig04, param1);
  //             //digitalWrite(dig03, param1);
  //             break;                       
  //           case 'm'://Return Analog read on all ports 
  //              Serial.print("A,");            
  //              Serial.print(analogRead(AnalogInput_0));                
  //              Serial.print(","); 
  //              Serial.print(analogRead(AnalogInput_1));
  //              Serial.print(","); 
  //              Serial.print(analogRead(AnalogInput_2)); 
  //              Serial.print(","); 
  //              Serial.println(analogRead(AnalogInput_3));    
  //           break;
            
  //           case 'o'://D4
  //             // digitalWrite(dig04, (uint8_t) param1);   
  //             break; 
                        
  //           case 'z':
  //             Serial.println("B1.3");        
  //             break;        
  //         }//end switch block
  //       }//end if block           
  //     }//end while loop}
  // }

// void loop() {

//   // Check if data is available on serial port
//   if (Serial.available() > 0) {
//     String inputString = Serial.readStringUntil('\n');  // Read until newline

//     // Parse the input string
//     if (inputString.length() >= 3) {  // Minimum: "a1,0"

//       char command = inputString[0];  // First character is the command

//       // Find comma position to split the payload
//       int commaPos = inputString.indexOf(',');
      
//       if (commaPos > 0) {
//         // Extract first integer (between char and comma)
//         String firstNumStr = inputString.substring(1, commaPos);
//         int firstNum = firstNumStr.toInt();
       
//         // Extract second integer (after comma)
//         String secondNumStr = inputString.substring(commaPos + 1);
//         int secondNum = secondNumStr.toInt();
     
//         // Debug output
//         // Serial.print("Command: ");
//         // Serial.println(command);
//         // Serial.print("First payload: ");
//         // Serial.println(firstNum);
//         // Serial.print("Second payload: ");
//         // Serial.println(secondNum);
//         //  digitalWrite(dig04, firstNum); 
//         // Process command using switch case
//         handleCommand(command, firstNum, secondNum);
//       } else {
         
//         Serial.println("Error: Invalid format (missing comma)");
//       }
//     } else {
//       Serial.println("Error: Input string too short");
//     }
//   }
// }

// // Function to handle different commands
void handleCommand(char command, int param1, int param2) {
  //  Serial.print("Command: ");
  //     Serial.print(command);
  //     Serial.print(", Value1: ");
  //     Serial.print(param1);
  //     Serial.print(", Value2: ");
  //     Serial.println(param2);

        if(command != '\0')
        {          
          switch(command)
          {
            case 'e'://Servo 4
              servo4.write(constrain(param1, 0, 180));  
              // maestro.setTarget(MOTOR_0, MOTOR_STOP_0 + param1);
              break;
            case 'f'://Servo 5
              servo5.write(constrain(param1, 0, 180));  
              // maestro.setTarget(MOTOR_1, MOTOR_STOP_1 + param1);
              break;
            case 'g'://              
              // digitalWrite(dig05, param1);
              break;
            case 'h'://SW1            
              digitalWrite(dig02, param1);
              break;  
            case 'i'://SW2              
              digitalWrite(dig03, param1);
              break;                          
            case 'k'://D5
              //digitalWrite(dig05, param1);
              // digitalWrite(dig02, param1);
              break; 
            case 'l'://D4
              // digitalWrite(dig04, param1);
              //digitalWrite(dig03, param1);
              break;                       
            case 'm'://Return Analog read on all ports 
               Serial.print("A,");            
               Serial.print(analogRead(AnalogInput_0));                
               Serial.print(","); 
               Serial.print(analogRead(AnalogInput_1));
               Serial.print(","); 
               Serial.print(analogRead(AnalogInput_2)); 
               Serial.print(","); 
               Serial.println(analogRead(AnalogInput_3));    
            break;
            
            case 'o'://D4
              // digitalWrite(dig04, (uint8_t) param1);   
              break; 
                        
            case 'z':
              Serial.println("B1.3");        
              break;        
          }//end switch block
        }//end if block  
}

  /*
  * Stop all servo motors and set to zero speed
  */
  void stopAllServos(){
    //servo3.write(constrain(STOP, 0, 180)); 
    //servo5.write(constrain(STOP, 0, 180));
  }
