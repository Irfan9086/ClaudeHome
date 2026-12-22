from mcp.server.fastmcp import FastMCP
import paho.mqtt.client as mqtt
from typing import Literal
import json
import time
import os

# MQTT Client Setup

# MQTT Broker Configuration

 
BROKER = os.environ["MQTT_BROKER"]
PORT = 8883

# UserName or Password
 
MQTT_USER = os.environ["MQTT_USER"]
MQTT_PASS = os.environ["MQTT_PASS"]
 

# Topics(Subscribe)

TOPIC_TEMP = "gemini_home_esp32_01/temperature"
TOPIC_LIGHT = "gemini_home_esp32_01/light"
TOPIC_FAN = "gemini_home_esp32_01/fan"

# Topics(Publish)

TOPIC_LIGHT_SET = "gemini_home_esp32_01/light/set"
TOPIC_FAN_SET = "gemini_home_esp32_01/fan/set"



state = {
    "temperature": None, "light": None, "fan": None
         }

def on_connect(client, userdata, flags, reason_code, properties):
    client.subscribe("gemini_home_esp32_01/temperature")
    client.subscribe("gemini_home_esp32_01/light")
    client.subscribe("gemini_home_esp32_01/fan")

def on_message(client, userdata, msg):
    value = msg.payload.decode().strip()
    if msg.topic == "gemini_home_esp32_01/temperature":
        state["temperature"] = value
    elif msg.topic == "gemini_home_esp32_01/light":
        state["light"] = value.upper()
    elif msg.topic == "gemini_home_esp32_01/fan":
        state["fan"] = value.upper()

mqtt_client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="gemini_home_esp32_02")
mqtt_client.username_pw_set(MQTT_USER, MQTT_PASS)
mqtt_client.tls_set()
mqtt_client.on_connect = on_connect
mqtt_client.on_message = on_message
mqtt_client.connect(BROKER, PORT, keepalive=60)
mqtt_client.loop_start()


# MCP Server Setup
cludemcp = FastMCP(
    "cludemcp",
    host="0.0.0.0",
    port=int(os.environ.get("PORT", 10000)),
    streamable_http_path="/mcp-x7k2q9fa83nd",
    )



@cludemcp.tool()
def control_device(device: Literal["light", "fan"], action: Literal["on", "off"]) -> dict:
    topic = TOPIC_LIGHT_SET if device == "light" else TOPIC_FAN_SET
    mqtt_client.publish(topic, action, qos=1)

    target_state = action.upper()
    deadline = time.time() + 2.0
    while time.time() < deadline:
        if state[device] == target_state:
            return {"device": device, "state": target_state, "confirmed": True}
        time.sleep(0.2)

    return {
        "device": device,
        "action": action,
        "confirmed": False,
        "message": f"Publish sent for {device} -> {action}; awaiting ESP32 state update."
    }


@cludemcp.tool()

def get_status(target : Literal["Temperature", "Light","Fan","All"]) -> dict:
    if target == "Temperature":
        return {
            "Information": state["temperature"],
            "message": f"Status of {target} is retrieved successfully."
        }
    elif target == "Light":
        return {
            "Information": state["light"],
            "message": f"Status of {target} is retrieved successfully."
        }
    elif target == "Fan":
        return {
            "Information": state["fan"],
            "message": f"Status of {target} is retrieved successfully."
        }
    elif target == "All":
        return {
            "Information": state,
            "message": f"Status of {target} is retrieved successfully."
        }

if __name__ == "__main__":
    cludemcp.run(transport="streamable-http")
     






