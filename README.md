# ClaudeHome

A small IoT project that lets you control a room's light and fan, and read the room temperature, just by chatting with Claude in natural language.

"Turn on the light." · "Switch the fan off." · "What's the temperature in my room?"

Claude talks to a custom MCP (Model Context Protocol) server, which talks to an MQTT broker in the cloud, which talks to an ESP32 wired to relays and a temperature sensor.

## Folder Structure
- `ClaudHome/` — ESP32 firmware (`src/main.cpp`, `include/secrets.h` ignored locally)
- `cludemcp/` — Python MCP server (`streamable-http` transport)
- `.gitignore` — Root ignore rules for virtual environments, build artifacts, and secrets

## MQTT Topics
- Publish (ESP32): `gemini_home_esp32_01/temperature`, `gemini_home_esp32_01/light`, `gemini_home_esp32_01/fan`
- Subscribe / Control (ESP32): `gemini_home_esp32_01/light/set`, `gemini_home_esp32_01/fan/set`

## Setup
1. **ESP32:** Create `ClaudHome/include/secrets.h` with Wi-Fi and MQTT macros (do not commit it), then build and upload with PlatformIO.
2. **MCP Server:** Set `MQTT_BROKER`, `MQTT_USER`, `MQTT_PASS`, and `PORT` as environment variables (e.g., on Render) and run the server.