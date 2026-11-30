# SIMA-UNCIBNOR

Sistema Automático de Monitoreo Remoto de Bajo Costo para Torres Verticales de Hidroponía en Esquema Acuapónico, validado en laboratorio del Instituto Tecnológico de Tepic para la Unidad Nayarit del CIBNOR (UNCIBNOR).

## Arquitectura
- **Nodo sensor:** ESP32 + DS18B20 (temperatura del agua) + DHT22 (temperatura y humedad ambiental).
- **Comunicación:** Wi-Fi mediante bróker MQTT (Eclipse Mosquitto) cada 10 segundos.
- **Servidor local (Ubuntu):** Script receptor en Python (`servidor/escuchar_hidroponia.py`) + base de datos relacional MariaDB (`base_datos/schema.sql`).
- **Visualización y respaldo:** Tablero en tiempo real con Grafana y exportación automática en CSV hacia Google Drive mediante Rclone y Cron (`servidor/auto_sync_hidroponia.sh`).

## Estructura del repositorio
- `esp32/` — Código fuente del microcontrolador ESP32.
- `servidor/` — Scripts de recepción MQTT y respaldo automático a la nube.
- `base_datos/` — Esquema SQL de la base de datos `cibnor` y tabla `datos_hidroponia`.
- `grafana/` — Archivo JSON del tablero de monitoreo.
- `docs/` — Diagramas del circuito y capturas de validación.
