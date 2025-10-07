/*#include <SoftwareSerial.h>

SoftwareSerial servoSerial(10, 11); // RX, TX

const int servoID_X = 1; // ID del servo X
const int servoID_Y = 2; // ID del servo Y

void setup() {
  Serial.begin(115200);
  servoSerial.begin(115200);
  delay(1000);

  // Leer y mostrar posiciones iniciales
  leerPosicion(servoID_X);
  leerPosicion(servoID_Y);
}

void loop() {
  if (Serial.available()) {
    String comando = Serial.readStringUntil('\n');
    if (comando.startsWith("X")) {
      float anguloX = comando.substring(1).toFloat();
      moverServo(servoID_X, anguloX);
    } else if (comando.startsWith("Y")) {
      float anguloY = comando.substring(1).toFloat();
      moverServo(servoID_Y, anguloY);
    }
  }
}

void leerPosicion(int id) {
  byte comando[] = {0xFF, 0xFF, id, 0x02, 0x04, 0x00, 0x00, 0x00};
  byte checksum = 0;
  for (int i = 2; i < 7; i++) {
    checksum += comando[i];
  }
  comando[7] = ~checksum;

  servoSerial.write(comando, sizeof(comando));
  delay(100);
  
  if (servoSerial.available() >= 9) {
    byte respuesta[9];
    servoSerial.readBytes(respuesta, 9);
    if (respuesta[2] == id && respuesta[4] == 0x04) {
      int angulo = (respuesta[5] << 8) | respuesta[6];
      Serial.print("Posición actual del servo ");
      Serial.print(id);
      Serial.print(": ");
      Serial.println(angulo);
    }
  }
}

void moverServo(int id, float angulo) {
  angulo = constrain(angulo, 0, 4095); // Limitar entre 0 y 4095
  byte comando[] = {0xFF, 0xFF, id, 0x04, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00};
  uint16_t anguloInt = (uint16_t)angulo;  // convierte a entero

  comando[5] = (byte)(anguloInt & 0xFF);
  comando[6] = (byte)((anguloInt >> 8) & 0xFF);

  byte checksum = 0;
  for (int i = 2; i < 9; i++) {
    checksum += comando[i];
  }
  comando[9] = ~checksum;

  servoSerial.write(comando, sizeof(comando));
  delay(100);
  
  // Confirmar movimiento
  leerPosicion(id);
}
*/
// Simulación de 2 servomotores sin librerías
float servoX = 0.0; // ángulo del servo X
float servoY = 0.0; // ángulo del servo Y
float tolerance = 2.0; // tolerancia de 2 grados

void setup() {
  Serial.begin(9600); // inicializamos la comunicación serial
}

void loop() {
  // 1. Revisamos si hay datos disponibles en Serial
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n'); // leemos hasta fin de línea
    input.trim(); // eliminamos espacios

    if (input == "start") {
      // Enviar los ángulos actuales con formato "X100.34,Y34.23"
      sendServoAngles();
    } else {
      // Intentamos interpretar un mensaje con ángulos "X234.54,Y103.0" o en otro orden
      parseAndSetAngles(input);
      // Devolvemos los ángulos con tolerancia
      sendServoAngles();
    }
  }

  // Simulación opcional: mover los servos lentamente
  simulateServos();
}

// Función para enviar los ángulos por Serial con 2 decimales
void sendServoAngles() {
  Serial.print("X");
  Serial.print(servoX, 2);
  Serial.print(",Y");
  Serial.println(servoY, 2);
}

// Función para interpretar el mensaje recibido y actualizar ángulos
void parseAndSetAngles(String message) {
  int xIndex = message.indexOf('X');
  int yIndex = message.indexOf('Y');
  
  float newX = servoX;
  float newY = servoY;

  if (xIndex != -1) {
    int comma = message.indexOf(',', xIndex);
    String valX = message.substring(xIndex + 1, comma == -1 ? message.length() : comma);
    newX = valX.toFloat();
  }

  if (yIndex != -1) {
    int comma = message.indexOf(',', yIndex);
    String valY = message.substring(yIndex + 1, comma == -1 ? message.length() : comma);
    newY = valY.toFloat();
  }

  // Aplicamos tolerancia de 2 grados
  if (abs(newX - servoX) > tolerance) {
    servoX = newX;
  }

  if (abs(newY - servoY) > tolerance) {
    servoY = newY;
  }
}

// Función de simulación para mover servos lentamente (opcional)
void simulateServos() {
  // Por ejemplo, podemos incrementar los ángulos para probar
  servoX += 0.01;
  servoY += 0.02;

  // Limitar a 0-180
  if (servoX > 180) servoX = 0;
  if (servoY > 180) servoY = 0;

  delay(10);
}
