import glob
import struct
from subprocess import Popen
import time
import serial  # type: ignore
import socket
import json

BAUDRATE = 115200
BASE_ADDRESS = ("192.168.1.50", 2005)
RPI_ADDRESS = ("0.0.0.0", 2005)
DATA_SIZE = struct.calcsize("i")
SOCKET_TIME_OUT = 0.1
SERIAL_TIME_OUT = 0.5


class ArduinoRouter:
    def __init__(self):
        self.client_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.client_socket.settimeout(SOCKET_TIME_OUT)
        self.client_socket.bind(RPI_ADDRESS)

        self.connection = None

        self.__connect_to_arduino()
        self.__set_permissions()

    def __set_permissions(self):
        Popen(f"chmod +rw {self.port}", shell=True)

    def __connect_to_arduino(self):
        while True:
            try:
                self.port = glob.glob("/dev/ttyUSB*")[0]
            except IndexError:
                print("Arduino is not connected")
                if self.connection:
                    self.connection.close()
                time.sleep(1)
            else:
                if not self.connection or self.connection.closed:
                    print("Arduino Connected")
                    self.connection = serial.Serial(
                        self.port, baudrate=BAUDRATE, timeout=SERIAL_TIME_OUT
                    )
                return

    def update(self):
        self.__connect_to_arduino()

        try:
            data, server = self.client_socket.recvfrom(DATA_SIZE)
        except socket.timeout:
            print("No new data from server")
            return
        except socket.error as e:
            print(f"Client error: {e}")
            return

        unpacked_data = struct.unpack("i", data)
        print(f"Recieved payload {unpacked_data} from {server}")

        assert self.connection
        self.connection.write(f"{unpacked_data}\n".encode())

        line = self.connection.readline().decode("ascii").strip()
        if line:
            try:
                data = float(line)
            except ValueError:
                print(f"Could not convert {line} to float")
                return

            payload = struct.pack("f", data)

            try:
                self.client_socket.sendto(payload, server)
            except socket.error as e:
                print(f"Could not send payload to {server}")

    def run(self):
        while True:
            self.update()


if __name__ == "__main__":
    router = ArduinoRouter()
    router.run()
