#include <Servo.h>
const int servo_pin = 5;

const int step_dir = 2;
const int step_pin = 3;
const int step_rev = 200; //1.8 deg

const int photo_sensor_pin[] = {A0,A1,A2,A3,A4,A5,A6,A7,A7 + 1,A7 + 2};
const int photo_angle[] = {0,36,72,108,144,180,216,252,288,324,360}; 

Servo servo;
int angle = 0;
void move_step(int steps){
  digitalWrite(step_dir, steps >= 0);
  if(steps < 0) steps *= -1;
  for(int i = 0; i < steps ; i++){
    digitalWrite(step_pin, HIGH);
    delay(50);
    digitalWrite(step_pin, LOW);
  }
}

int angle_step(int val){
  return (int)((float)val / 1.8);
}

int direction(void){
  int ind = -1, temp = 0;
  for(int i = 0; i < 10; i++){
    int val = analogRead(photo_sensor_pin[i]) >> 4;
    if(val > temp) temp = val, ind = i;
  }
  return ind;
}

void initial_orientation(){
  int servo_angle = 90;
  for(int i = 45; i; i /= 2){
    if(direction() != -1){
      int step_axis = (int)( (float)i * cos( (float)photo_angle[direction()] / 180.0 * PI) );
      int servo_axis = (int)( (float)i * sin( (float)photo_angle[direction()] / 180.0 * PI) );
      move_step(angle_step(step_axis));
      servo_angle += servo_axis;
      servo.write(servo_angle);
    }
  }
  angle = servo_angle;
}
void setup(){
  servo.attach(servo_pin);
  servo.write(90);
  pinMode(step_pin, OUTPUT);
  pinMode(step_dir, OUTPUT);
  initial_orientation();
}

bool is_balance(){
  int comp = analogRead(photo_sensor_pin[0]) >> 4;
  for(int i = 1; i < 10; i++){
    if( (analogRead(photo_sensor_pin[i]) >> 4) != comp) return false;
  }
  return true;
}

void loop(){
  if(!is_balance()){
    if(direction() != -1){
      int step_axis = (int)( 2.0 * cos( (float)photo_angle[direction()] / 180.0 * PI) );
      int servo_axis = (int)( 2.0 * sin( (float)photo_angle[direction()] / 180.0 * PI) );
      move_step(angle_step(step_axis));
      angle += servo_axis;
      servo.write(angle);
      delay(1000);
    }
  }
}
