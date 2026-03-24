# Control de Motor DC vía WiFi (ESP32)

Este proyecto permite controlar un motor DC (usando un puente H L298N) a través de una red WiFi creada por un ESP32 (Modo Access Point). La interfaz se carga en el navegador del celular o computadora conectada a la red.

## Características
- **Modo AP**: El ESP32 crea su propia red WiFi ("TET2026-GrupoX").
- **Interfaz Web Dinámica**: Control sin recarga de página usando AJAX/Fetch.
- **Microcontrolador**: ESP32 DevKit V1.
- **Controlador de Motor**: L298N u otro compatible con señales digitales.

## Conexiones (ESP32 -> L298N)
- GPIO 26 -> IN1
- GPIO 27 -> IN2
- GND -> GND

## Instrucciones de Uso
1. Sube el código `wifiEsp32Motor.ino` a tu ESP32.
2. Desde tu celular, conéctate a la red WiFi llamada `TET2026-GrupoX` (o el nombre que hayas configurado).
3. Abre tu navegador y entra en la dirección `192.168.4.1`.
4. ¡Usa los botones para controlar el motor!

## Licencia
Este proyecto está bajo la licencia **Creative Commons Attribution-NonCommercial 4.0 International (CC BY-NC 4.0)**. 
Consulta el archivo [LICENSE](LICENSE) para ver el texto completo.

## Descargo de Responsabilidad
El código se ofrece "tal cual", sin garantías de ningún tipo, y el usuario lo utiliza bajo su propio riesgo. El autor no se hace responsable de daños causados por el uso de este software o hardware asociado.

---
**Autor:** Francisco Fuentes
**Editor:** Alejandro Rebolledo (arebolledo@udd.cl)
**Fecha:** Marzo 2026
