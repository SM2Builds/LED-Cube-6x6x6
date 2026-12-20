//Pin Config
int dataPin = 4;
int latchPin = 5;
int clockPin = 6;

//defines for Mandala
int VALUE = 0x80;
int VALUE2 = 0x04;
int m = 5;
int n = 0;

byte SR[7]; // array SR[0-5] -> Rows, SR[6] -> GND Levels

int LEVEL[6] = {0xF8, 0xF4, 0xEC, 0xDC, 0xBC, 0x7C}; //array for levels
 
void setup() {
  // put your setup code here, to run once:
  pinMode(dataPin, OUTPUT);
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  rows_forward();
  rows_backward();
  EH();
  EH();
  MANDALA();
  MANDALA();
  MANDALA();
  flash();
  cube2x2();
  cube4x4();
  cube6x6();
  full();
  delay(250);
  flash();

  //full();
  //rows_forward();
  //rows_backward();
  //EH();
}

//Output
void shift_out() {
  digitalWrite(latchPin, 0);
  for (int i = 0; i < 7; i++) {
    shiftOut(dataPin, clockPin, MSBFIRST, SR[i]);
  }
  digitalWrite(latchPin, 1);
}

//clear
void clear() {
  for (int i = 0; i < 6; i++) {
    SR[i] = 0x00;          

  }
  SR[6] = 0xFC;
  shift_out();   
}

//all LEDs on
void full() {                
  for (int i = 0; i < 6; i ++) { 
    SR[i] = 0xFC;
  }
  SR[6] = 0x00;              
  shift_out();
}

void flash() {
  for (int repeat = 0; repeat < 5; repeat++){
    full();
    delay(100);
    clear();
    delay(100);
  }
}

//levels
void rows_forward() {
  SR[6] = 0x00;
  for (int i = 0; i <= 5; i ++) {
    SR[i] = 0xFC;
    shift_out();
    delay(100);
    SR[i] = 0x00;
  }
}

//levels
void rows_backward() {
  SR[6] = 0x00;
  for (int i = 5; i >= 0; i --) { 
    SR[i] = 0xFC;
    shift_out();
    delay(100);
    SR[i] = 0x00;
  }
}

void test(){
  SR[6] = 0xFB;
  SR[5] = 0xFC;
  shift_out();
}

void one() {
  SR[6] = 0x00;
  SR[2] = SR[3] = 0x30;
  shift_out();
}

void EH() {

  int VALUE[6] = { 0x00, 0xF4, 0x94, 0xFC, 0x94, 0xF4 };  //array for values Shiftregister 0-5

  for (int m = 0; m <= 4; m++) {
    for (int repeat = 0; repeat < 15; repeat++){
      for (int i = 0; i <= 5; i++) {
      SR[6] = LEVEL[i];
      SR[m] = VALUE[i];
      SR[m+1] = VALUE[i];
      shift_out();
      delay(1);
      clear();
      }
    }
  }

  for (int m = 4; m >= 0; m--) {
    for (int repeat = 0; repeat < 15; repeat++){
      for (int i = 0; i <= 5; i++) {
      SR[6] = LEVEL[i];
      SR[m] = VALUE[i];
      SR[m+1] = VALUE[i];
      shift_out();
      delay(1);
      clear();
      }
    }
  }
}

void MANDALA() {
  if (n <= 3) {
    for (int i = 0; i <= m; i++) {
    SR[6] = 0x00;
    SR[n] = VALUE2;
    shift_out();
    delay(30);
    clear();
    VALUE2 = (VALUE2 << 1);
  }
  for (int i = 0; i <= m; i++) {
    SR[6] = 0x00;
    SR[i] = VALUE;
    shift_out();
    delay(30);
    clear();
  }
  for (int i = 0; i <= m; i++) {
    SR[6] = 0x00;
    SR[5] = VALUE2;
    shift_out();
    delay(30);
    clear();
    VALUE2 = (VALUE2 >> 1);
  }
  for (int i = m; i >= 1; i--) {
    SR[6] = 0x00;
    SR[i] = VALUE2;
    shift_out();
    delay(30);
    clear();
  }
  m = m - 1;
  n = n + 1;
  }
  else {
    n = 0;
    m = 5;
  }
}

void cube2x2() {
  SR[6] = 0xCF;
  SR[2] = SR[3] = 0x30;
  shift_out();
  delay(500);
}

void cube4x4() {

  for (int repeat = 0; repeat < 200; repeat ++) {
    SR[6] = 0xB7;
    SR[1] = SR[4] = 0x78;
    SR[2] = SR[3] = 0x48;
    shift_out();
    delayMicroseconds(5);
    clear();
    delayMicroseconds(5);

    SR[6] = 0xCF;
    SR[1] = SR[4] = 0x48;
    shift_out();
    delayMicroseconds(5);
    clear();
    delayMicroseconds(5);


  }
}

void cube6x6() {

  for (int repeat = 0; repeat < 200; repeat ++) {
    SR[6] = 0x7B;
    SR[0] = SR[5] = 0xFF;
    SR[1] = SR[2] = SR[3] = SR[4] = 0x84;
    shift_out();
    delayMicroseconds(5);
    clear();
    delayMicroseconds(5);

    SR[6] = 0x84;
    SR[0] = SR[5] = 0x84;
    shift_out();
    delayMicroseconds(5);
    clear();
    delayMicroseconds(5);

  }
}