#include <cstring>
#include <iostream>
#include <memory>
#include <unistd.h>
#include <vector>

// 🛠️ [트러블슈팅 완료]: 일반 PC 컴파일러(G++/Clang)를 위한 데이터 타입 및 클래스
// 선언
using status_t = int32_t;
class Parcel;

// ====================================================================
// [구글 순정 복사본] 안드로이드 표준 데이터 수송 상자: Parcel
// ====================================================================
class Parcel {
private:
  std::vector<uint8_t> mStorage; // 바이트 단위의 실제 리눅스 메모리 버퍼
  mutable size_t mReadPos = 0;   // 읽기 포인터

public:
  // 유저 데이터를 바이트 기기어로 직렬화 (Write)
  void writeInt32(int32_t val) {
    size_t currentSize = mStorage.size();
    mStorage.resize(currentSize + sizeof(int32_t));
    std::memcpy(&mStorage[currentSize], &val, sizeof(int32_t));
  }

  // 커널을 타고 넘어온 바이트 데이터를 다시 복원 (Read)
  int32_t readInt32() const {
    if (mReadPos + sizeof(int32_t) > mStorage.size())
      return 0;
    int32_t val;
    std::memcpy(&val, &mStorage[mReadPos], sizeof(int32_t));
    mReadPos += sizeof(int32_t);
    return val;
  }

  size_t dataSize() const { return mStorage.size(); }
  void clear() {
    mStorage.clear();
    mReadPos = 0;
  }
};

// 인터페이스 명령어 정의 (모빌린트 NPU 가속 명령 예시)
enum {
  CMD_RUN_INFERENCE = 1, // NPU 모델 추론 시작 명령
  CMD_GET_TEMP = 2       // NPU 칩셋 현재 온도 체크 명령
};

// ====================================================================
// [구글 순정 복사본 1] BBinder (Binder Base / 서버의 본체)
// ====================================================================
class BBinder {
public:
  virtual ~BBinder() = default;

  // 💡 핵심 시스템 콜 수신부: 커널 드라이버(/dev/binder)가 ioctl 전송을 받으면
  // 이 함수를 깨웁니다.
  virtual status_t onTransact(uint32_t code, const Parcel &data, Parcel *reply,
                              uint32_t flags = 0) {
    std::cout << "[Kernel /dev/binder] -> [BBinder] 시스템 콜 인터럽트 발생!"
              << std::endl;
    return 0;
  }
};

// ====================================================================
// [실무 구현] MobilintNpuService (BBinder를 상속받은 진짜 하드웨어 서비스)
// ====================================================================
class MobilintNpuService : public BBinder {
public:
  status_t onTransact(uint32_t code, const Parcel &data, Parcel *reply,
                      uint32_t flags = 0) override {
    switch (code) {
    case CMD_RUN_INFERENCE: {
      std::cout
          << "[Server: NPU 서비스] 🚀 대용량 AI 텐서 추론 명령을 수신했습니다."
          << std::endl;

      // 데이터 박스에서 전송된 텐서 정보(예: 차원 크기)를 꺼냄
      int32_t tensorSize = data.readInt32();
      std::cout << "[Server: NPU 서비스] 입력 텐서 크기: " << tensorSize
                << " MB" << std::endl;
      std::cout
          << "[Server: NPU 서비스] [Zero-Copy 완료] 하드웨어 가속기 구동 중..."
          << std::endl;

      // 결과 전송
      reply->writeInt32(200); // 성공 코드 반환
      return 0;
    }
    case CMD_GET_TEMP: {
      std::cout << "[Server: NPU 서비스] 🌡️ 현재 NPU 칩셋 온도 요청 수신."
                << std::endl;
      reply->writeInt32(42); // 42도 반환
      return 0;
    }
    default:
      return -1;
    }
  }
};

// ====================================================================
// [구글 순정 복사본 2] BpBinder (Binder Proxy / 클라이언트 대리인)
// ====================================================================
class BpBinder {
private:
  std::shared_ptr<BBinder> mTarget;

public:
  BpBinder(std::shared_ptr<BBinder> target) : mTarget(target) {}

  // 💡 핵심 시스템 콜 송신부
  status_t transact(uint32_t code, const Parcel &data, Parcel *reply,
                    uint32_t flags = 0) {
    std::cout << "[BpBinder] " << code
              << "번 명령을 Parcel 박스에 싸서 transact() 호출!" << std::endl;
    std::cout << "[BpBinder] 가상 메모리 장벽을 넘어 리눅스 커널 /dev/binder로 "
                 "시스템 콜 진입..."
              << std::endl;
    usleep(200000); // 커널 레이턴시 레이어 시뮬레이션 (0.2초)

    return mTarget->onTransact(code, data, reply, flags);
  }
};

// ====================================================================
// [실행부] 프로세스 간 통신(IPC) 테스트 벤치
// ====================================================================
int main() {
  std::cout
      << "===================================================================="
      << std::endl;
  std::cout << "=== 구글 순정 libbinder.so 네이티브 아키텍처 테스트 ==="
            << std::endl;
  std::cout
      << "===================================================================="
      << std::endl;

  // 1. 서버 구동
  std::shared_ptr<BBinder> serviceHost = std::make_shared<MobilintNpuService>();

  // 2. 클라이언트 원격 제어 리모컨(Proxy) 획득
  BpBinder npuRemoteController(serviceHost);

  // ----------------------------------------------------------------
  // 시나리오 1: NPU 가속 추론 실행 요청
  // ----------------------------------------------------------------
  std::cout << "\n------------------------------------------------"
            << std::endl;
  Parcel request;
  Parcel reply;

  std::cout << "[Client 앱 레이어] NPU에게 25MB 용량의 가속 추론 요청 명령 하달"
            << std::endl;
  request.writeInt32(25);

  npuRemoteController.transact(CMD_RUN_INFERENCE, request, &reply);

  int32_t statusResult = reply.readInt32();
  std::cout << "[Client 앱 레이어] 결과 코드 수신 완료: " << statusResult
            << " (성공)" << std::endl;

  // ----------------------------------------------------------------
  // 시나리오 2: NPU 온도 체크
  // ----------------------------------------------------------------
  std::cout << "\n------------------------------------------------"
            << std::endl;
  request.clear();
  reply.clear();

  std::cout << "[Client 앱 레이어] NPU 현재 칩셋 온도 모니터링 요청"
            << std::endl;
  npuRemoteController.transact(CMD_GET_TEMP, request, &reply);

  int32_t tempResult = reply.readInt32();
  std::cout << "[Client 앱 레이어] 수신된 NPU 실시간 온도: " << tempResult
            << " *C" << std::endl;

  std::cout << "\n=== 레벨 2 네이티브 바인더 실습 종료 ===" << std::endl;
  return 0;
}