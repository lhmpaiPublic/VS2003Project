#define IANYQ		0

//////////////////////////////////////////////////////////////
//
//  MSP_bIsInstalled의 인자인 DWORD *로 리턴해주는 설치 상태값
#define NOT_INSTALLED		0
#define ONLY_INFORMATION	1		// MSP_Install 만 호출된 상태임
#define INSTALLED			2		// MSP_Install이 호출되었고 드라이버가 정상적으로 설치된 상태임


extern "C" __declspec(dllexport) BOOL ANYQ_bSetModelInformation(UINT);
extern "C" __declspec(dllexport) BOOL ANYQ_bInstall(char *);
extern "C" __declspec(dllexport) void ANYQ_Uninstall(BOOL);
extern "C" __declspec(dllexport) BOOL ANYQ_bIsConnected(void);
extern "C" __declspec(dllexport) BOOL ANYQ_bIsInstalled(DWORD  *);