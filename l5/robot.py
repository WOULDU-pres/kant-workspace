import math
from robot_utils.motion import drive, forward, turn
from sensors import Lidar, Imu

class WheelMotor:
    def __init__(self, device):
        self._device = device

    @staticmethod
    def validate(speed):
        if not math.isfinite(speed) or abs(speed) > 0.22:
            raise ValueError("속도는 -0.22~0.22 m/s의 유한한 값이어야 합니다.")

    def set_speed(self, speed):
        self.validate(speed)
        self._device.set_speed(speed)

class RobotController:
    def __init__(self, bot):
        self._bot = bot
        self.left = WheelMotor(bot.left_motor)
        self.right = WheelMotor(bot.right_motor)
        self.lidar = Lidar("front", "virtual-lidar", bot.lidar)
        self.imu = Imu("body", "virtual-imu", bot.imu)
        self.lidar.connect()
        self.imu.connect()

    def set_wheels(self, left, right):
        # 두 값 모두 검사한 뒤에 장치에 명령을 보낸다.
        WheelMotor.validate(left)
        WheelMotor.validate(right)
        self.left.set_speed(left)
        # TODO 1: 셀 13처럼 오른쪽 바퀴에도 속도를 준다. self.right의 set_speed에 right를 넣는다.
        pass

    def drive(self, left, right, duration):
        return drive(self._bot, left, right, duration)

    def forward(self, distance, speed=0.12, timeout=25.0):
        return forward(self._bot, distance, speed, timeout)

    def turn(self, angle, speed=0.08, timeout=25.0):
        # TODO 2: 셀 15처럼 turn에 self._bot, angle, speed, timeout을 차례로 넣고 결과를 turned에 담는다.
        turned = 0.0
        return turned

    def stop(self):
        self._bot.stop()

    def sample_motion(self, left, right, samples):
        """실제 모터를 유지하면서 0.1초마다 센서를 읽는다."""
        readings = []
        try:
            self.set_wheels(left, right)
            for _ in range(samples):
                self._bot.wait(0.1)
                readings.append(self.lidar.read())
            return readings
        finally:
            self.stop()
            # TODO 3: 셀 13처럼 self._bot의 wait를 호출해 1.0초 동안 감속한다.
            pass
