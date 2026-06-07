/*
 * PROYECTO: Semáforo Inteligente Adaptativo con LED RGB
 * DESCRIPCIÓN: Control de tráfico dinámico utilizando un solo LED RGB para los estados.
 * Mezcla de color Rojo + Verde para lograr el estado Amarillo.
 */

// --- Definición de Pines para el LED RGB ---
const int PIN_RGB_ROJO = 4;
const int PIN_RGB_VERDE = 2;
const int PIN_RGB_AZUL = 3;

// --- Pines de Sensores ---
const int PIN_TRIG = 5;
const int PIN_ECHO = 6;
const int PIN_PEATON = 7;
const int PIN_HUMEDAD = A0;

// --- Umbrales de Configuración ---
const int UMBRAL_DISTANCIA_VEHICULO = 20; // cm para considerar auto en espera
const int UMBRAL_HUMEDAD_LLUVIA = 600;     // Umbral analógico de lluvia

// --- Definición de Estados del Semáforo ---
enum EstadosSemaforo {
  ESTADO_VERDE,
  ESTADO_AMARILLO,
  ESTADO_ROJO
};
EstadosSemaforo estadoActual = ESTADO_VERDE;

// --- Variables de Tiempo Dinámicas (Milisegundos) ---
unsigned long tiempoModificadoVerde = 5000;
unsigned long tiempoModificadoAmarillo = 2000;
unsigned long tiempoModificadoRojo = 5000;
unsigned long tiempoAnteriorEstado = 0;

void setup() {
  Serial.begin(9600);
  
  // Configuración de Pines del LED RGB
  pinMode(PIN_RGB_ROJO, OUTPUT);
  pinMode(PIN_RGB_VERDE, OUTPUT);
  pinMode(PIN_RGB_AZUL, OUTPUT);
  
  // Configuración de Pines de Sensores
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_PEATON, INPUT);
  
  // Inicializar estado de las luces y el temporizador
  actualizarLedRGB();
  tiempoAnteriorEstado = millis();
}

void loop() {
  // 1. Lectura de Sensores
  long distancia = obtenerDistancia();
  bool peatonDetectado = (digitalRead(PIN_PEATON) == LOW); // Lógica inversa del HW-201
  int nivelHumedad = analogRead(PIN_HUMEDAD);
  
  // 2. Adaptación Dinámica de Tiempos basada en Entorno
  calcularTiemposAdaptativos(distancia, peatonDetectado, nivelHumedad);
  
  // 3. Monitoreo Serial Diagnóstico
  imprimirMonitoreo(distancia, peatonDetectado, nivelHumedad);

  // 4. Máquina de Estados (No Bloqueante)
  unsigned long tiempoActual = millis();
  
  switch(estadoActual) {
    case ESTADO_VERDE:
      if (peatonDetectado) {
        estadoActual = ESTADO_AMARILLO;
        tiempoAnteriorEstado = tiempoActual;
        actualizarLedRGB();
      } 
      else if (tiempoActual - tiempoAnteriorEstado >= tiempoModificadoVerde) {
        estadoActual = ESTADO_AMARILLO;
        tiempoAnteriorEstado = tiempoActual;
        actualizarLedRGB();
      }
      break;
      
    case ESTADO_AMARILLO:
      if (tiempoActual - tiempoAnteriorEstado >= tiempoModificadoAmarillo) {
        estadoActual = ESTADO_ROJO;
        tiempoAnteriorEstado = tiempoActual;
        actualizarLedRGB();
      }
      break;
      
    case ESTADO_ROJO:
      if (tiempoActual - tiempoAnteriorEstado >= tiempoModificadoRojo) {
        estadoActual = ESTADO_VERDE;
        tiempoAnteriorEstado = tiempoActual;
        actualizarLedRGB();
      }
      break;
  }
  
  delay(100); 
}

// --- Funciones de Lectura Métrica ---
long obtenerDistancia() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  
  long duracion = pulseIn(PIN_ECHO, HIGH, 30000); 
  if(duracion == 0) return 400; 
  
  return duracion / 58.2; 
}

// --- Lógica Adaptativa de Tiempos ---
void calcularTiemposAdaptativos(long dist, bool peaton, int humedad) {
  tiempoModificadoVerde = 5000;
  tiempoModificadoAmarillo = 2000;
  tiempoModificadoRojo = 5000;

  bool estaLloviendo = (humedad > UMBRAL_HUMEDAD_LLUVIA); // Corrección: mayor a umbral

  if (estaLloviendo) {
    tiempoModificadoVerde += 3000;    
    tiempoModificadoAmarillo += 1500; 
    tiempoModificadoRojo += 2000;     
  }

  if (dist < UMBRAL_DISTANCIA_VEHICULO && dist > 0) {
    tiempoModificadoVerde += 4000;    
  }
}

// --- CONTROL DE COLOR EN LED RGB ---
void actualizarLedRGB() {
  switch (estadoActual) {
    case ESTADO_VERDE:
      digitalWrite(PIN_RGB_ROJO, LOW);
      digitalWrite(PIN_RGB_VERDE, HIGH);
      digitalWrite(PIN_RGB_AZUL, LOW);
      break;
      
    case ESTADO_AMARILLO:
      digitalWrite(PIN_RGB_ROJO, HIGH);
      digitalWrite(PIN_RGB_VERDE, HIGH);
      digitalWrite(PIN_RGB_AZUL, LOW);
      break;
      
    case ESTADO_ROJO:
      digitalWrite(PIN_RGB_ROJO, HIGH);
      digitalWrite(PIN_RGB_VERDE, LOW);
      digitalWrite(PIN_RGB_AZUL, LOW);
      break;
  }
}

// --- Salida Serial ---
void imprimirMonitoreo(long dist, bool peaton, int humedad) {
  Serial.print("DIST:"); Serial.print(dist); Serial.print("cm | ");
  Serial.print("PEATON:"); Serial.print(peaton ? "SI" : "NO"); Serial.print(" | ");
  Serial.print("HUMEDAD:"); Serial.print(humedad); Serial.print(" | ");
  Serial.print("ESTADO_RGB:");
  if(estadoActual == ESTADO_VERDE) Serial.println("VERDE");
  if(estadoActual == ESTADO_AMARILLO) Serial.println("AMARILLO (R+G)");
  if(estadoActual == ESTADO_ROJO) Serial.println("ROJO");
}