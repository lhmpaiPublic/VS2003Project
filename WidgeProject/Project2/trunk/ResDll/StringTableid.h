
//스트링 ID 전체
#define IDS_BUTTONSKIN                  3001
#define IDS_BUTTONMASK                  3002
#define IDS_ANIDLGSKIN                  3101
#define IDS_ANIDLGMASK                  3102
#define IDS_GNDLGSKIN                   3103
#define IDS_GNDLGMASK                   3104
#define IDS_WATCHSKIN                   3105
#define IDS_WATCHMASK                   3106
#define IDS_ANIDLGSKINAA                3201
#define IDS_ANIDLGSKINAB                3202
#define IDS_ANIDLGSKINAC                3203
#define IDS_ANIDLGSKINAD                3204
#define IDS_ANIDLGSKINAE                3205
#define IDS_WATCHSKINAA                 3211
#define IDS_GNDLGSKINAA                 3241
#define IDS_GNDLGSKINAB                 3242
#define IDS_GNDLGSKINAC                 3243
#define IDS_ANIDLGMASKAA                3301
#define IDS_ANIDLGMASKAB                3302
#define IDS_ANIDLGMASKAC                3303
#define IDS_ANIDLGMASKAD                3304
#define IDS_ANIDLGMASKAE                3305
#define IDS_WATCHMASKAA                 3311
#define IDS_WATCHMASKAB                 3312
#define IDS_WATCHMASKAC                 3313
#define IDS_GNDLGMASKAA                 3341
#define IDS_GNDLGMASKAB                 3342
#define IDS_GNDLGMASKAC                 3343
#define IDS_TOOLTIPTEXT                 4000
#define IDS_TOOLTIPTEXT_1               4001
#define IDS_TOOLTIPTEXT_2               4002
#define IDS_TOOLTIPTEXT_3               4003
#define IDS_BUTCAPTION_1                4101
#define IDS_BUTCAPTION_2                4102
#define IDS_BUTCAPTION_3                4103
#define IDS_BUTCAPTION_4                4104
#define IDS_LISTDEFAULTITEM_1           4201
#define IDS_LISTDEFAULTITEM_2           4202
#define IDS_DLGSETTING_MAINMENU         5000
#define IDS_DLGSETTING_1                5001
#define IDS_DLGSETTING_2                5002
#define IDS_DLGSETTING_3                5003
#define IDS_DLGSETTING_4                5004
#define IDS_DLGSETTING_5                5005
#define IDS_DLGSETTINGFORM_1            5021
#define IDS_DLGSETTINGFORM_2            5022
#define IDS_DLGSETTINGFORM_3            5023
#define IDS_DLGSETTINGFORM_4            5024
#define IDS_DLGSETTINGFORM_5            5025
#define IDS_DLGSETTING_SUBMENUBUTTON    5100
#define IDS_DLGSETTINGSUBBUTAA_1        5101
#define IDS_SUBMENUBUTTONAA_1           5121
#define IDS_SUBMENUBUTTONAA_2           5122
#define IDS_SUBMENUBUTTONAA_3           5123
#define IDS_SUBMENUBUTTONAA_4           5124
#define IDS_SUBMENUBUTTONAA_5           5125
#define IDS_SUBMENUBUTTONAA_6           5126
#define IDS_SUBMENUBUTTONAA_7           5127
#define IDS_SUBMENUBUTTONAA_8           5128
#define IDS_SUBMENUBUTTONAA_9           5129
#define IDS_SUBMENUBUTTONAA_10          5130
#define IDS_SUBMENUBUTTONAA_11          5131
#define IDS_SUBMENUBUTTONAA_BASEITEM    5141
#define IDS_DLGSETTING_SUBMENULISTBOX   5200
#define IDS_DLGSETTINGSUBLISTAA_1       5201
#define IDS_SUBMENULISTAA_1             5221
#define IDS_SUBMENULISTAA_2             5222
#define IDS_SUBMENULISTAA_3             5223
#define IDS_SUBMENULISTAA_4             5224
#define IDS_DLGSETTING_WATCH            5300
#define IDS_DLGSETTINGWATCHAA_1         5301
#define IDS_DLGWATCHBUTTONAA_1          5321
#define IDS_DLGSETTING_SUBMENUGEN       5400
#define IDS_DLGSETTINGSUBMENUGENAA_1    5401
#define IDS_DLGSETTINGSUBMENUGENBUTTONAA_1 5421
#define IDS_DLGSETTINGSUBMENUGENEDITAA_1 5431
#define IDS_DLGSETTINGSUBMENUGENEDITAA_2 5432

//스트링 정보 파일
//버튼 스킨 로드 정보(버튼 스킨을 로드할 개수와 스킨 id 처음과 끝 id를 기록한다)
#define IDS_BUTTONSKIN                  3001
//세팅 값 : 13,BUTTONSKIN,1001,1013 
//         갯수,리소스이름,처음리소스ID,마지막리소스ID
//버튼 마스크 로드 정보(버튼 마스크 로드 개수와 마스크 id 처음과 끝 id를 기록한다)
#define IDS_BUTTONMASK                  3002
//세팅 값 : 6,BUTTONMASK,2001,2006
//        갯수,리소스이름,처음리소스ID,마지막리소스ID

//메인 DLG 애니메이션 스킨 로드 정보(버튼 스킨을 로드할 개수와 스킨 id 처음과 끝 id를 기록한다)
#define IDS_ANIDLGSKIN                  3101
//세팅 값 : 5,3201,3205
//         갯수,처음로드할 스트링ID, 마지막로드할 스트링ID
//         3201 => 16,ANIDLGSKINAA,1101,1116
//      스트링값=> 갯수,리소스이름,처음리소스ID,마지막리소스ID

//메인 DLG 애니메이션 마스크 로드 정보(버튼 스킨을 로드할 개수와 스킨 id 처음과 끝 id를 기록한다)
#define IDS_ANIDLGMASK                  3102
//세팅 값 : 5,3301,3305
//         갯수,처음로드할 스트링ID, 마지막로드할 스트링ID
//         3301 => 16,ANIDLGMASKAA,2101,2116
//      스트링값=> 갯수,리소스이름,처음리소스ID,마지막리소스ID

//일반 DLG 스킨 로드 정보(버튼 스킨을 로드할 개수와 스킨 id 처음과 끝 id를 기록한다)
#define IDS_GNDLGSKIN                   3103
//세팅 값 : 2,3241,3242
//         갯수,처음로드할 스트링ID, 마지막로드할 스트링ID
//         3241 => 7,GNDLGSKINAA,1121,1127
//      스트링값=> 갯수,리소스이름,처음리소스ID,마지막리소스ID

//일반 DLG 마스크 로드 정보(버튼 스킨을 로드할 개수와 스킨 id 처음과 끝 id를 기록한다)
#define IDS_GNDLGMASK                   3104
//세팅 값 : 2,3341,3342
//         갯수,처음로드할 스트링ID, 마지막로드할 스트링ID
//         3341 => 7,GNDLGMASKAA,2121,2127
//      스트링값=> 갯수,리소스이름,처음리소스ID,마지막리소스ID

//시계 DLG 스킨 로드 정보(스킨 하나)
#define  IDS_WATCHSKIN					3105
//세팅값 : 1,3211,3211
//       갯수,처음로드할 스트링ID, 마지막으로 로드할 스트링 ID
//       3211 => 1,WATCHDLGSKINAA,1981,1981
//      스트링값 => 갯수,리소스이름,처음로드할 리소스 ID, 마지막 리소스 ID
//시계 DLG 마스크 로드정보(마스크: 큰바늘, 작은 바늘)
#define  IDS_WATCHMASK					3106
//세팅값	2,3311,3321
//         갯수,처음로드할 스트링ID, 마지막로드할 스트링 ID
//       3311  => 60,WATCHDLGMASKAA,2801,2860
//     스트링값 =>갯수,리소스이름,처음로드할 리소스ID, 마지막로드할리소스 ID

//툴팁 텍스트 저장
#define IDS_TOOLTIPTEXT                 4000
//툴팁
#define IDS_TOOLTIPTEXT_1               4001
#define IDS_TOOLTIPTEXT_2               4002
//버튼 캡션
#define IDS_BUTCAPTION_1                4101
#define IDS_BUTCAPTION_2                4102
#define IDS_BUTCAPTION_3                4103

//메인 메뉴 세팅 스트링
#define IDS_DLGSETTING_MAINMENU         5000
//세팅 값 : 1,16,200,5001,5005
//         기본,프래임수,반지름,처음로드할 스트링ID, 마지막으로 로드할 스트링ID
//         5001 => 3342,3242,0,30,151,4001
//     스트링값 => 저정소마스크이미지ID,저장소스킨이미지ID,애니메이션세팅값,애니메이션스피드,커서이미지,툴팁스트링ID

//서브 메뉴 세팅 스트링	
//버튼 DLG
#define IDS_DLGSETTING_SUBMENUBUTTON    5100
//세팅 값 : 1,0,0,5101,5101
//          기본,,,처음로드할 스트링 ID, 마지막으로 로드할 스트링 ID
//         5101=>3342,3242,30,151,5121,5128,5141
//       스트링값=> DLG 마스크ID,DLG 스킨ID,프레임속도,커서ID,버튼로드스트링첫번째ID, 버튼로드스트링마지막ID,메뉴목초기 목록및 버튼생성ID
//       5121=>1005,2002,151,4002,30,50,1001
//      스트링값=>BUT 스킨ID,BUT 마스크 ID,캡션,커서ID,툴팁ID,초기x좌표,초기y좌표,버튼ID세팅값
//      5141 => 5129,5130,4201,4202        초기 데이터 및 추가 삭제 버튼 추가
//     스트링=>동적메뉴버튼 첫번째 ID, 동적메뉴버튼 마지막ID, 초기데이터 1번째,초기데이타 마지막(동적메뉴 버튼생성 및 초기 아이템 설정)
//    5129 => 1005,2002,4101,151,4002,20,50,1001
//   버튼스트링값=>BUT 스킨 ID,BUT 마스크 ID,캡션,커서ID,툴팁ID,,초기x좌표,초기y좌표,버튼ID세팅값
//리스트 DLG
#define IDS_DLGSETTING_SUBMENULISTBOX   5200
//세팅값 : 1,0,0,5201,5201
//        기본,,,처음로드할 스트링 ID, 마지막으로 로드할 스트링 ID
//         5201=>3341,3241,30,151,5221,5223,5224
//       스트링값=> DLG 마스크ID,DLG 스킨ID,프레임속도,커서변경ID,버튼로드스트링첫번째ID, 버튼로드스트링마지막ID, 리스트스트링 ID
//       5221=> 1005,2002,4101,151,4002,20,50,1001
//      버튼스트링값=>BUT 스킨ID,BUT 마스크ID,캡션ID,커서ID,툴팁ID,초기x좌표,초기y좌표,서브클래싱 버튼ID세팅값
//      5224 => 1007,151,4003,4201,4202
//     리스트스트링값 => BUT 스킨 ID, 커서ID,툴팁ID, 기본추가아이템시작ID, 기본추가아이템 마지막 ID


//시계 메뉴 세팅 스트링
#define IDS_DLGSETTING_WATCH            5300
//세팅값  : 1,0,0,5301,5301
//        기본,,,처음로드할 스트링 ID, 마지막으로 로드할 스트링 ID
//         5301 => 3211,3311,3312,3313,30,151,5321,5321
//     스트링값 => 스킨,시마스크,분마스크,초마스크,프레임속도,마우스커서,첫번째로드할 버튼 스트링 ID, 마지막 로드할 버튼 스트링 ID
//      5321   =>  1005,2002,0,151,4002,30,50,1001
//    버튼스트링=> 버튼스킨,버튼마스크,캡션,마우스ID,툴팁ID,초기좌표x, 초기좌표y,버튼ID

//서브메뉴의 서브 세팅 스트링
#define IDS_DLGSETTING_SUBMENUGEN		5400
//세팅값  : 1,0,0,5401,5401
//       기본,0,0,처음로드할 스트링ID, 마지막로드할 스트링 ID
//       5401 => 3243,0,3343,0,151,5421,5421
//    스트링값 => 스킨ID,인덱스,마스크ID, 인덱스,마우스ID, 첫번째버튼스트링ID, 마지막버튼 스트링ID
//      5421   =>  1005,2002,0,151,4002,30,50,1001
//    버튼스트링=> 버튼스킨,버튼마스크,캡션,마우스ID,툴팁ID,초기좌표x, 초기좌표y,버튼ID