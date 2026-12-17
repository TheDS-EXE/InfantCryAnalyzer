#pragma once
#include <Arduino.h>
#define MODE_NORMAL      0   
#define MODE_SERVO_TEST  1   
#define MODE_LED_TEST    2   
#define MODE_MIC_TEST    3   
#define MODE_BOTH_TEST   4  
#define MODE_IOT_DEMO    5  
#define MODE_BROKEN      6   
#define RUN_MODE         MODE_BROKEN

#define SOUND_TRIGGER_PEAK 1500

#define USE_EDGE_IMPULSE 1

#define EI_INFERENCING_HEADER <abdelrahman.1e-project-1_inferencing.h>

#define CRY_LABEL "cry"

#define CRY_THRESHOLD     0.70f  
#define CRY_CONSECUTIVE   2     
#define CRY_HOLD_MS       4000   

//MIC
#define MIC_I2S_PORT          0     
#define PIN_MIC_SCK           26   
#define PIN_MIC_WS            25   
#define PIN_MIC_SD            33    
#define MIC_USE_RIGHT_CHANNEL false 
#define MIC_SHIFT             11   

//SERVO
#define PIN_SERVO             13
#define SERVO_CLOSED_ANGLE    0      
#define SERVO_OPEN_ANGLE      160   
#define SERVO_MIN_US          500   
#define SERVO_MAX_US          2400
#define SERVO_DETACH_WHEN_IDLE true  
#define SERVO_SETTLE_MS       600  

//LED
#define PIN_LED               27
#define LED_ACTIVE_HIGH       false  
#define LED_FLASH_MS          250  

//ThingSpeak
#define ENABLE_IOT            1    
#define IOT_INTERVAL_MS       20000  

#define SERIAL_BAUD           115200
#define PRINT_EVERY_PREDICTION 1    