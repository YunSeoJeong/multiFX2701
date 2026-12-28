# MultiFX

기타 멀티이펙터의 C++ Core를 JUCE와 libDaisy 없이 빌드하고 테스트할 수 있습니다.
현재 DSP 계층에는 샘플 하나에 선형 게인을 적용하는 `DSP::apply_gain`이 있습니다.

## 준비

아래 명령은 Windows PowerShell 기준입니다. `CMakeLists.txt`가 있는 프로젝트 루트에서 실행하세요.

- Visual Studio 2022의 **C++를 사용한 데스크톱 개발** 워크로드
- CMake와 CTest를 실행할 수 있는 환경 (아래 명령은 CMake 3.28.1에서 확인)
- 테스트용 Catch2 v3. CMake가 설치된 패키지를 찾지 못하면 첫 구성 시 GitHub에서 v3.8.0을 내려받으므로 인터넷 연결이 필요합니다.

## Debug 빌드 및 전체 테스트

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -DBUILD_TESTING=ON
cmake --build build --config Debug --target CoreTests
ctest --test-dir build -C Debug --output-on-failure --no-tests=error
```

`CoreTests`를 빌드하면 `Core`도 함께 빌드됩니다. 소스만 수정했다면 두 번째 명령부터 다시 실행하세요.

CTest에 `CoreTests` 실행 파일 하나를 등록했으므로 전체 테스트가 통과하면 `1/1`로 표시됩니다.
개별 테스트 이름과 결과는 아래 명령으로 확인할 수 있습니다.

## Catch2 테스트 선택 실행

```powershell
# 전체 테스트 목록
.\build\Debug\CoreTests.exe --list-tests

# Gain 테스트만 실행하고 성공한 비교 결과도 출력
.\build\Debug\CoreTests.exe '[Gain]' -s

# Catch2 버전 확인 테스트만 실행
.\build\Debug\CoreTests.exe '[Core]'
```

Gain 테스트는 계수가 `1`일 때 원음 유지, `0.5`일 때 부호 유지와 진폭 절반, `0`일 때 무음 출력을 확인합니다.

## Core만 Release로 빌드

테스트 없이 정적 라이브러리만 필요하면 별도 빌드 폴더를 사용합니다.
이 구성에서는 Catch2를 다운로드하지 않습니다.

```powershell
cmake -S . -B build-core -G "Visual Studio 17 2022" -DBUILD_TESTING=OFF
cmake --build build-core --config Release --target Core
```

빌드 결과는 `build-core\Release\Core.lib`입니다.
