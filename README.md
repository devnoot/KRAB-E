# KRAB-E

## Sub-Systems

### Communication

User communicates with ESP32 via a bluetooth controller.

ESP32 relays command via message spec over serial to Arduino.

#### Message Spec

The ESP32 sends a command starting with `<` and ending with `>`

The format is `<key:value>`

##### Examples

Set the left-front leg coxa servo to 90 degrees.

`<LF_COXA:90>`

Set the right-middle leg femur servo to 120 degrees.

`<RM_FEMUR:120>`

