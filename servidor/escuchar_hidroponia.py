import paho.mqtt.client as mqtt
import mysql.connector

db = mysql.connector.connect(
    host="127.0.0.1",
    user="raspi",
    password="TU_CONTRASENA",
    database="cibnor"
)

temp_amb = None
hum_amb = None
temp_agua = None

def al_recibir_mensaje(client, userdata, msg):
    global temp_amb, hum_amb, temp_agua
    topic = msg.topic
    payload = msg.payload.decode().strip()

    try:
        valor = float(payload)

        if topic == "colmena/ambiente/temp":
            temp_amb = valor
            print(f"Temp Ambiente (DHT22): {temp_amb}°C")
        elif topic == "colmena/ambiente/hum":
            hum_amb = valor
            print(f"Hum Ambiente (DHT22): {hum_amb}%")
        elif topic == "colmena/cria/temp":
            temp_agua = valor
            print(f"Temp Agua (DS18B20): {temp_agua}°C")

        if temp_amb is not None and hum_amb is not None and temp_agua is not None:
            db.ping(reconnect=True)
            cursor = db.cursor()
            sql = "INSERT INTO datos_hidroponia (temp_ambiente, humedad_ambiente, temp_agua) VALUES (%s, %s, %s)"
            cursor.execute(sql, (temp_amb, hum_amb, temp_agua))
            db.commit()
            cursor.close()
            print(f"REGISTRADO -> Amb: {temp_amb}°C | Hum: {hum_amb}% | Agua: {temp_agua}°C\n")

            temp_amb, hum_amb, temp_agua = None, None, None

    except ValueError:
        print(f"Dato no numérico en [{topic}]: {payload}")
    except Exception as e:
        print("Error al guardar:", e)

cliente = mqtt.Client()
cliente.on_message = al_recibir_mensaje
cliente.connect("localhost", 1883, 60)
cliente.subscribe("colmena/#")

print("Escuchando solo colmena/# y guardando en cibnor.datos_hidroponia...")
cliente.loop_forever()
