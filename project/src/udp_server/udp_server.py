import random
import socket
import time

import protobuf.schema_pb2 as schema


ENGINE_TEMPERATURE_RANGE = (-10, 140)
GEARBOX_TEMPERATURE_RANGE = (-10, 100)
COOLANT_TEMPERATURE_RANGE = (-50, 130)
RPM_RANGE = (1000.0, 2000.0)
BATTERY_VOLTAGE_RANGE = (9.5, 15.8)
CAN_VOLTAGE_RANGE = (3.8, 6.2)
SPEED_RANGE = (0, 100)

IP_ADDRESS = "127.0.0.1"
PORT = 5005

PRECISION = 2

INFO_MESSAGES = [
    "Engine temperature",
    "Gearbox temperature",
    "Coolant temperature",
    "Engine RPM",
    "Battery voltage (12V)",
    "CAN voltage (5V)",
    "Engine speed"
]


class ReadingType:
    ENGINE_TEMPERATURE = 0
    GEARBOX_TEMPERATURE = 1
    COOLANT_TEMPERATURE = 2
    ENGINE_RPM = 3
    BATTERY_VOLTAGE = 4
    CAN_VOLTAGE = 5
    SPEED_READING = 6


def generate_random_reading(type):
    message = schema.ReadingMessage()
    match type:
        case (ReadingType.ENGINE_TEMPERATURE):
            message.temperature_reading.value = random.randint(
                *ENGINE_TEMPERATURE_RANGE
            )
            message.temperature_reading.type = (
                schema.TemperatureReading.ENGINE_TEMPERATURE
            )
        case (ReadingType.GEARBOX_TEMPERATURE):
            message.temperature_reading.value = random.randint(
                *GEARBOX_TEMPERATURE_RANGE
            )
            message.temperature_reading.type = (
                schema.TemperatureReading.GEARBOX_TEMPERATURE
            )
        case (ReadingType.COOLANT_TEMPERATURE):
            message.temperature_reading.value = random.randint(
                *COOLANT_TEMPERATURE_RANGE
            )
            message.temperature_reading.type = (
                schema.TemperatureReading.COOLANT_TEMPERATURE
            )
        case ReadingType.ENGINE_RPM:
            message.rpm_reading.raw_value = str(
                round(random.uniform(*RPM_RANGE), PRECISION)
            )
            normalized = round(float(message.rpm_reading.raw_value)/100) * 100
            offset = random.randint(-100, 100) if random.random() >= 0.5 else 0
            message.rpm_reading.value = normalized + offset
        case ReadingType.BATTERY_VOLTAGE:
            message.voltage_reading.value = round(
                random.uniform(*BATTERY_VOLTAGE_RANGE), PRECISION
            )
            message.voltage_reading.type = (
                schema.VoltageReading.BATTERY_VOLTAGE
            )
        case ReadingType.CAN_VOLTAGE:
            message.voltage_reading.value = round(
                random.uniform(*CAN_VOLTAGE_RANGE), PRECISION
            )
            message.voltage_reading.type = (
                schema.VoltageReading.CAN_VOLTAGE
            )
        case ReadingType.SPEED_READING:
            message.speed_reading.value = random.randint(
                *SPEED_RANGE
            )
    message.message = INFO_MESSAGES[type] if random.random() >= 0.0 else ""
    return message


def get_value_string(message):
    name = message.WhichOneof("reading")
    match name:
        case "temperature_reading":
            return f"{message.temperature_reading.value}"
        case "rpm_reading":
            return (f"{message.rpm_reading.value} "
                f"({message.rpm_reading.raw_value})")
        case "voltage_reading":
            return f"{message.voltage_reading.value:.2g}"
        case "speed_reading":
            return f"{message.speed_reading.value}"


def mainloop(udp_socket):
    while True:
        type = random.randint(0, len(INFO_MESSAGES)-1)
        message = generate_random_reading(type)

        serialized_message = message.SerializeToString()
        udp_socket.sendto(serialized_message, (IP_ADDRESS, PORT))

        print(f"Sent a packet: {len(serialized_message):3}B", end="")
        print(f"{get_value_string(message):>18}", end="")
        print(f"{message.message if message.message else "":>25}")

        time.sleep(random.uniform(0.1, 1.0))


def main():
    udp_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

    try:
        mainloop(udp_socket)
    except KeyboardInterrupt:
        print("\nShutting down the server.")
    finally:
        udp_socket.close()


if __name__ == "__main__":
    main()
