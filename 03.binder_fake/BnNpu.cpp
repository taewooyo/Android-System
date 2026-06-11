#include <cstring>
#include <iostream>
#include <memory>
#include <unistd.h>
#include <vector>

// AIDLL 컴파일러가 자동으로 생성한 파일예시
// --------------------------------------------------------------------
// 여전히 언어/커널 장벽을 넘기 위한 수송 박스
// --------------------------------------------------------------------
class Parcel {
private:
  std::vector<uint8_t> mStorage;
  mutable size_t mReadPos = 0;

public:
  void writeInt32(int32_t val) {
    size_t currentSize = mStorage.size();
    mStorage.resize(currentSize + sizeof(int32_t));
    std::memcpy(&mStorage[currentSize], &val, sizeof(int32_t));
  }
  int32_t readInt32() const {
    if (mReadPos + sizeof(int32_t) > mStorage.size())
      return 0;
    int32_t val;
    std::memcpy(&val, &mStorage[mReadPos], sizeof(int32_t));
    mReadPos += sizeof(int32_t);
    return val;
  }
  void clear() {
    mStorage.clear();
    mReadPos = 0;
  }
};

// AIDL 내부 통신용 명령어 번호 고유 정의 (사람이 매핑할 필요 없음!)
enum { TRANSACTION_runInference = 1, TRANSACTION_getNpuTemperature = 2 };

// --------------------------------------------------------------------
// [AOSP 순정 라이브러리] 모든 바인더 서버의 조상, BBinder
// --------------------------------------------------------------------
class BBinder {
public:
  virtual ~BBinder() = default;

  // 리눅스 커널(/dev/binder)이 수신 프로세스를 깨우면 최초로 터지는 수신 안테나
  virtual int onTransact(uint32_t code, const Parcel &data, Parcel *reply) {
    return 0;
  }
};

// ====================================================================
// 🤖 [Level 3 핵심] AIDL 컴파일러가 자동 생성한 통역사 (BnMobilintNpu)
// ====================================================================
class BnMobilintNpu : public BBinder { // ◀ 태우님의 통찰대로 BBinder를 상속!
public:
  // 1. 부모(BBinder)의 수신 함수를 오버라이딩하여 통역 루프를 가동합니다.
  int onTransact(uint32_t code, const Parcel &data, Parcel *reply) override {
    std::cout
        << "\n[BnMobilintNpu 통역사] 🔊 BBinder 부모로부터 커널 신호 토스 받음!"
        << std::endl;

    switch (code) {
    case TRANSACTION_runInference: {
      std::cout << "[BnMobilintNpu 통역사] 📦 Parcel 상자 해체 분석 중..."
                << std::endl;

      // 💾 [자동화 1]: 레벨 2에서 손으로 짰던 readInt32() 포장 풀기를 대신 수행
      int32_t tensorSize = data.readInt32();
      int32_t _aidl_return = 0;

      std::cout
          << "[BnMobilintNpu 통역사] 🏃‍♂️ 해독 완료! 데이터("
          << tensorSize << "MB) 들고 태우님의 진짜 하드웨어 함수 호출!"
          << std::endl;

      // 🔥 [자동화 2]: 최종 자식(MobilintNpuService)이 구현한 알맹이 함수 호출!
      this->runInference(tensorSize, &_aidl_return);

      // 💾 [자동화 3]: 영수증(결과 데이터)을 다시 Parcel에 써서 돌려줄 준비
      reply->writeInt32(_aidl_return);
      return 0;
    }
    case TRANSACTION_getNpuTemperature: {
      std::cout << "[BnMobilintNpu 통역사] 🌡️ 온도 센서 조회 명령 해독 완료!"
                << std::endl;
      int32_t _aidl_return = 0;

      // 태우님의 온도 조회 알맹이 함수 호출!
      this->getNpuTemperature(&_aidl_return);

      reply->writeInt32(_aidl_return);
      return 0;
    }
    default:
      return -1;
    }
  }

  // 2. 💡 구글 컴파일러가 선언해 둔 "순수 가상 함수(=0)" 뼈대
  // "이 안테나를 가져다 쓸 모빌린트 엔지니어는 반드시 이 하드웨어 제어 함수
  // 2개를 채워 넣으시오!"라는 계약서입니다.
  virtual int runInference(int32_t tensorSize, int32_t *_aidl_return) = 0;
  virtual int getNpuTemperature(int32_t *_aidl_return) = 0;
};

// ====================================================================
// 🌟 [실무 구현] 태우님이 작성하게 될 진짜 모빌린트 하드웨어 핵심 서비스
// ====================================================================
class MobilintNpuService : public BnMobilintNpu { // ◀ 구글 통역사를 상속!
public:
  // 지저분한 Parcel 포장 풀기, switch 문은 부모(Bn)가 다 해줬으니,
  // 태우님은 오직 "순수 하드웨어 제어"에만 집중합니다!
  int runInference(int32_t tensorSize, int32_t *_aidl_return) override {
    std::cout << "[MobilintNpuService 알맹이] 🚀 [진짜 하드웨어 구동] "
                 "/dev/mobilint_npu 드라이버 가동!"
              << std::endl;
    std::cout << "[MobilintNpuService 알맹이] -> NPU 가속기로 대용량 "
              << tensorSize << "MB AI 텐서 연산 폭주 중..." << std::endl;

    *_aidl_return = 200; // 성공 영수증 끊기
    return 0;
  }

  int getNpuTemperature(int32_t *_aidl_return) override {
    std::cout << "[MobilintNpuService 알맹이] 🌡️ [진짜 하드웨어 구동] 칩셋 "
                 "온도 센서 I2C 레지스터 리딩..."
              << std::endl;

    *_aidl_return = 42; // 현재 온도 42도 반환
    return 0;
  }
};

// --------------------------------------------------------------------
// 가상 실행 테스트 벤치 (시뮬레이션)
// --------------------------------------------------------------------
int main() {
  std::cout << "=== 레벨 3 AIDL 배후 코드 동작 시뮬레이션 ===" << std::endl;

  // 1. 하드웨어 서비스 구동
  std::shared_ptr<BBinder> myNpuService =
      std::make_shared<MobilintNpuService>();

  // 2. 클라이언트가 25MB 짜리 인프런스 명령을 Parcel 상자에 담아 보냈다고 가정
  // (커널이 데이터 배달 완료한 시점)
  Parcel fakeIncomingData;
  fakeIncomingData.writeInt32(25);
  Parcel fakeReplyData;

  // 3. 커널이 서버를 깨우며 최초 조상인 BBinder의 onTransact()를 호출하는 순간!
  // 다형성(virtual)에 의해 구글 통역사(BnMobilintNpu)를 거쳐 태우님의 알맹이
  // 코드로 수직 하강합니다.
  myNpuService->onTransact(TRANSACTION_runInference, fakeIncomingData,
                           &fakeReplyData);

  // 4. 리턴된 영수증 확인
  int32_t result = fakeReplyData.readInt32();
  std::cout << "\n[Client 결과] 최종 수신된 영수증 결과 코드: " << result
            << std::endl;

  return 0;
}