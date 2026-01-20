import paho.mqtt.client as mqtt
import time

# MQTT Configuration
BROKER = "test.mosquitto.org"
PORT = 1883
BUS_NO = "14"
PING_TOPIC = f"bus/{BUS_NO}/ping"
UID_TOPIC = f"bus/{BUS_NO}/uid"

# Callback when connecting to broker
def on_connect(client, userdata, flags, rc):
    if rc == 0:
        print("[✅] Connected to MQTT broker!")
        client.subscribe(PING_TOPIC)
        client.subscribe(UID_TOPIC)
    else:
        print(f"[❌] Failed to connect, return code {rc}")

# Callback when message is received
def on_message(client, userdata, msg):
    print(f"[📩] Message received on {msg.topic}: {msg.payload.decode()}")

# Create MQTT client (without callback_api_version)
client = mqtt.Client(client_id="BusSimulator")
client.on_connect = on_connect
client.on_message = on_message

# Connect to broker
print("[🔄] Connecting to MQTT broker...")
client.connect(BROKER, PORT, 60)

# Start MQTT loop
client.loop_start()

# Test: Send a simulated UID every 5 seconds
while True:
    test_uid = "1111"
    print(f"[🚀] Publishing test UID: {test_uid}")
    client.publish(UID_TOPIC, test_uid)
    time.sleep(5)
