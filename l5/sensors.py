class Sensor:
    """학생 제어 코드의 센서 공통 인터페이스."""
    def __init__(self, name, port):
        self.name = name
        self.port = port
        self.is_connected = False

    def connect(self):
        # 여기서 실제 장치를 연결하지 않는다. 이미 만들어진 장치를 읽을 준비 상태로 바꾼다.
        self.is_connected = True

    def _require_connected(self):
        if not self.is_connected:
            raise RuntimeError("connect()를 먼저 호출하세요.")

    def read(self):
        raise NotImplementedError("자식 클래스가 read를 구현해야 합니다.")

class Lidar(Sensor):
    def __init__(self, name, port, device):
        super().__init__(name, port)
        self.device = device

    def read(self):
        self._require_connected()
        # TODO 1: 셀 14의 self.probe처럼 self.device의 read()를 호출해 value에 담는다.
        value = None
        return value

class Imu(Sensor):
    def __init__(self, name, port, device):
        super().__init__(name, port)
        self.device = device

    def read(self):
        self._require_connected()
        return self.device.read()

class Ultrasonic(Sensor):
    """실제 장치 없이 고정 거리를 반환하는 테스트 객체."""
    def __init__(self, name, port, distance):
        super().__init__(name, port)
        # TODO 2: 셀 5에서 name을 보관한 것처럼 매개변수 distance를 self.distance에 넣는다.
        self.distance = None

    def read(self):
        self._require_connected()
        return self.distance
