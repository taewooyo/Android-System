package com.platform.npu;

interface IPlatformNpu {
    /**
     * 1. NPU 전력 소비 모드 설정
     * - 클라이언트가 전력 모드 번호를 서버에 [전달]만 하므로 방향성은 'in'을 씁니다.
     * - C++의 int32_t로 변환될 'int' 타입을 매핑합니다.
     */
    void setPowerMode(in int mode);

    /**
     * 2. 하드웨어 고유 시리얼 넘버 조회
     * - 클라이언트가 빈 상자를 던지면 서버가 내용을 [채워서] 돌려주므로 'out'을 씁니다.
     * - C++의 std::string으로 변환될 'String' 타입을 매핑합니다.
     * - AIDL에서 String 배열을 out으로 쓸 때는 객체 공간 확보를 위해 String[] 구조를 활용합니다.
     */
    void getChipSerial(out String[] serialContainer);

    /**
     * 3. AI 텐서 데이터 추론 실행
     * - 입력 데이터 배열을 서버에 [전달]하므로 'in'을 씁니다.
     * - C++의 std::vector<int32_t>로 매핑되는 'int[]' 타입을 씁니다.
     * - 최종 추론 성공/실패 에러 코드를 클라이언트에 정수형('int')으로 반환합니다.
     */
    int predict(in int[] tensorData);
}
