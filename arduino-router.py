import glob
import struct
from subprocess import Popen
import time
import serial  # type: ignore
import socket

BAUDRATE = 115200
BASE_ADDRESS = ("192.168.1.50", 2005)
RPI_ADDRESS = ("0.0.0.0", 2005)
DATA_SIZE = struct.calcsize("i")


class ArduinoRouter:
    def __init__(self):
        self.client_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.client_socket.settimeout(0.1)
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
                    self.connection = serial.Serial(self.port, baudrate=BAUDRATE)
                return

    def update(self):
        self.__connect_to_arduino()

        try:
            data, server = self.client_socket.recvfrom(DATA_SIZE)
        except socket.timeout:
            print("Client server connection not connected")
            return
        except socket.error as e:
            print(f"Client error: {e}")
            return

        unpacked_data = struct.unpack("i", data)
        print(f"Client recieved payload {unpacked_data} from server {server}")

        assert self.connection
        self.connection.write(f"{unpacked_data}\n".encode())

    def run(self):
        while True:
            self.update()


if __name__ == "__main__":
    router = ArduinoRouter()
    router.run()
