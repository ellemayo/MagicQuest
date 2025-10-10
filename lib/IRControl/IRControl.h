#ifndef IR_CONTROL_H
#define IR_CONTROL_H

#include <Arduino.h>
// Forward declarations - don't include IRremote.hpp in header to avoid multiple definitions

#define IR_RECEIVE_PIN 14

// Kids Wands
#define WAND_AUGUST 20451
#define WAND_OPHELIA 22171
#define WAND_EVALETTE 22752

// MagiQuest protocol for IR
#define MAGIQUEST_PERIOD     1150
#define MAGIQUEST_MARK_ZERO  280
#define MAGIQUEST_SPACE_ZERO 850
#define MAGIQUEST_MARK_ONE   580
#define MAGIQUEST_SPACE_ONE  600
//#define MAGIQUEST_BITS 56

// we use an alternate `decode_type` for our IRremote decoding
//#define MAGIQUEST 11

// The magiquest payload is a bit different from the
// standard IRremote payload
union magiquest {
  uint64_t llword;
  uint8_t    byte[8];
  uint32_t  lword[2];
  struct {
    uint16_t magnitude;
    uint32_t wand_id;
    uint8_t  padding;
    uint8_t  scrap;
  } cmd ;
} ;

// hoist IRremote DEFs into our namespace for quick compatibility
#define ERR 0
#define DECODED 1

// Use analog 0 as our receiver
//int recv_pin = A0;

// Results as read from the IR sensor. We need to run this through
// the decodeMagiQuest function to get useful data.
//decode_results results;
extern magiquest data;  // External declaration - actual definition is in IRControl.cpp

void setup_ir();
uint32_t loop_ir();

// Function Definitions
int32_t  decodeMagiQuest(magiquest *mdata);

#endif