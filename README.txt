=====================================
 Brick Out! - 벽돌깨기 게임
=====================================

▶ 프로젝트 소개
----------------------------------------------------------
많은 사람들이 알고 있는 벽돌깨기 게임을 Qt 프레임워크를 기반으로 재구성하였습니다.
총 3단계로 구성되어 있으며, 각 단계별로 깨야할 벽돌의 줄 갯수가 늘어나게 됩니다.
ex) 1단계] 1줄 | 2단계] 2줄 | 3단계] 3줄
공을 떨어뜨리지 않은 상태로, 모든 벽돌을 부수기까지 걸리는 시간을 측정하여 랭킹에 기록합니다.

▶ 개발 환경
----------------------------------------------------------
- 언어: C++
- 프레임워크: Qt 6.8.3
- 개발 Tool: Qt Creator
- OS: Windows 10 이상
- 빌드 시스템: CMake, Ninja

▶ 실행 방법
----------------------------------------------------------
1. Qt가 설치된 환경에서 프로젝트 열기
2. 빌드 후 실행
3. 게임 시작 전, 아이디와 비밀번호를 입력하여 로그인 (아이디가 존재하지 않을 시, 새로 등록)
4. 로그인하면, 게임 시작화면이 나오면서 게임 시작, 랭킹 등의 버튼을 통해 원하는 기능을 실행

▶ 조작법
----------------------------------------------------------
- ← / → : 패들 이동

▶ 주요 기능
----------------------------------------------------------
- 볼륨 조절 위젯을 통한 배경음악 / 효과음 볼륨 조절, 음소거 기능
- 방향키를 활용한 패들 조작
- 입사각, 반사각을 활용한 공의 움직임
- 벽돌 깨기 시간 측정 시스템
- 픽셀 느낌의 랭킹 기록 UI [1,2,3등 색깔별 시각화(금,은,동)]
- 데이터베이스를 활용한 유저 데이터 관리 시스템(검색, 등록, 삭제 등)

▶ 파일 구성
----------------------------------------------------------
game/
├── GameObject/               # 게임 진행에 있어 필요한 Object들을 담아놓은 파일
│   ├── ballobject.cpp
│   ├── ballobject.h
│   ├── brickobject.cpp
│   ├── brickobject.h
│   ├── gameobject.cpp
│   ├── gameobject.h
│   ├── playerobject.cpp
│   └── playerobject.h
 |
├── Login/               # 유저 정보 관리를 위한 로그인, 회원가입 코드 및 ui
│   ├── login.cpp
│   ├── login.h
│   ├── login.ui
│   ├── signup.cpp
│   ├── signup.h
│   └── signup.ui
 |
├── Manager/               #게임 내 주요 기능을 관리하기 위한 매니저 코드 
│   ├── authmanager.cpp
│   ├── authmanager.h
│   ├── collisionmanager.cpp
│   ├── collisionmanager.h
│   ├── databasemanager.cpp
│   ├── databasemanager.h
│   ├── factorymanager.cpp
│   ├── factorymanager.h
│   ├── singletonmanager.h
│   ├── soundmanager.cpp
│   └── soundmanager.h
│ 
├── Player/               # 게임을 진행할 player들에 대한 정보를 담아놓은 클래스
│   ├── player.cpp
│   └── player.h
 |
├── Ranking/               # 게임 종료 후 기록을 랭킹에 등록해놓기 위한 코드 및 ui
│   ├── ranking.cpp
│   ├── ranking.h
│   └── ranking.ui
 |
├── resources/  #ui에 들어가는 소리들
│   ├── achievement.mp3        
│   ├── background.png          
│   ├── ball.mp3                   
│   ├── gamecountdown.mp3   
│   ├── gameover.mp3           
│   └── start_music.mp3         
 |
├── Scene/               # 게임 시작화면, 게임 scene ui 및 코드
│   ├── gameWidget.ui 
│   ├── scene.cpp
│   ├── scene.h
│   ├── start.ui
│   ├── startwidget.cpp
│   └── startwidget.h
│
├── gamemainwindow.cpp                   # 게임 진행 화면 코드 및 ui
├── gamemainwindow.h
├── gamemainwindow.ui
├── enumClass.h
├── Header.h
├── main.cpp
├── CMakeLists.txt          # CMake 빌드 설정 파일
├── README.txt              # 설명서 (본 파일)
└── resources.qrc 

▶ 문제점
----------------------------------------------------------
- 2개의 벽돌 사이에 공이 맞게 되면, 동시에 부숴지는 문제
- 패들에 공이 ""수직""으로 떨어질시, 무조건 오른쪽으로만 공이 튕기는 문제
- 단순한 공의 움직임 (패들에 어딜 맞든, 떨어진 방향의 반대 방향으로만 공이 튕기는 문제)
- 패들 옆면에 공이 떨어질때, 공이 패들 안쪽으로 끼는 문제

▶ 개발자
----------------------------------------------------------
조찬우 (게임 개발 및 데이터베이스 연동 담당)
이기창 (시작화면, 랭킹 시스템과 전반적인 ui 담당)

