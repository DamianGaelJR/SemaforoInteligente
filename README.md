# SemaforoInteli (Semáforo Inteligente Adaptativo con LED RGB)

Proyecto Arduino para simular un semáforo inteligente usando un LED RGB (Rojo/Amarillo/Verde) controlado por sensores:
- Sensor ultrasónico (HC-SR04 o equivalente) para detectar distancia de vehículos.
- Sensor de peatón (entrada digital).
- Sensor de humedad/lluvia (entrada analógica).

## Descripción
El sketch adapta los tiempos del ciclo del semáforo dinámicamente según:
- Si hay peatón detectado.
- Distancia detectada por el ultrasónico.
- Nivel de humedad (interpretado como lluvia cuando supera un umbral).

Los estados del semáforo se manejan con una máquina de estados **no bloqueante** (por tiempos con `millis()`).

## Archivo principal
- `SemaforoInteli.ino`

## Requisitos
- Arduino IDE
- Hardware compatible con los pines definidos en el sketch

## Cómo cargar
1. Abre `SemaforoInteli.ino` en Arduino IDE.
2. Selecciona la placa y puerto.
3. Compila y sube.

## Monitoreo Serial
El sketch imprime diagnósticos en el monitor serial con:
- Distancia (cm)
- Peatón detectado (SI/NO)
- Nivel de humedad
- Estado actual del semáforo

