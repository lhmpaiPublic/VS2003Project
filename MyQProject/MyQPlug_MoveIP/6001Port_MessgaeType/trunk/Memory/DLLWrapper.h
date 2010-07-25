#ifndef DLLWRAPPER_H
#define DLLWRAPPER_H

// based on LateLoad DLL Wrapper by Jason De Arte
// http://www.codeproject.com/useritems/LateLoad.asp

#include "LateLoad.h"

LATELOAD_BEGIN_CLASS(CDLLWrapper,	// the name of the class
					 UDLL,			// the DLL name
					 FALSE,			// FALSE = it will ONLY be loaded when 
									// any bound function is first used
					 TRUE)			// TRUE = FreeLibrary will be called 
									// in the destructor

	// Function Declaration, Zero Parameters, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function

	LATELOAD_FUNC_0(NULL,void *,STDAPICALLTYPE,UDLL_CreateCUSBDevice)

	// Function Declaration, One Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1(0,BOOL,STDAPICALLTYPE,UDLL_DeviceExist,void *)

	// Function Declaration, One Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1(0,DWORD,STDAPICALLTYPE,UDLL_GetDeviceState,void *)

	// Function Declaration, One Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1(0,DWORD,STDAPICALLTYPE,UDLL_GetLastError,void *)

	// Function Declaration, 2 Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_GetTotalSectorNum,void *,DWORD *)

	// Function Declaration, 2 Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_GetFwVersion,void *,BYTE *)

	// Function Declaration, 2 Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_GetDeviceString,void *,BYTE *)

	// Function Declaration, One Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1(0,DWORD,STDAPICALLTYPE,UDLL_GetFormatProgress,void *)

	// Function Declaration, 2 Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0,DWORD,STDAPICALLTYPE,UDLL_Format,void *,Format_Param *)

	// Function Declaration, One Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1(0,BOOL,STDAPICALLTYPE,UDLL_FlushFileBuffer,void *)

	// Function Declaration, 4 Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_4(0,BOOL,STDAPICALLTYPE,UDLL_ChangePassword,void *,char *, char *, char *)

	// Function Declaration, 2 Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_GetPasswordHint,void *,char *)

	// Function Declaration, 3 Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_TestPassword,void *,char *, BOOL)

	// Function Declaration, 1 Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1(0,BOOL,STDAPICALLTYPE,UDLL_Logout,void *)

	// Function Declaration, 1 Parameter, returns nothing
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1_VOID(STDAPICALLTYPE,UDLL_RefreshFileSystem,void *)

	// Function Declaration, 2 Parameter, returns a value 
	//
	// ErrorResult, Default return value if the function could 
	//              not be loaded & it is called anyways
	// ReturnType,  type of value that the function returns
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_GetSerialNumber,void *,BYTE *)

	// Function Declaration, One Parameter, returns nothing 
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1_VOID(STDAPICALLTYPE,UDLL_DestroyCUSBDevice,void *)

	// Function Declaration, 3 Parameter, returns a value 
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_3(0, BOOL,STDAPICALLTYPE,UDLL_GetDeviceID,void *, WORD *, WORD *)

	// Function Declaration, 3 Parameter, returns a value 
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_3(0, BOOL,STDAPICALLTYPE,UDLL_GetInquiryString,void * , char *, char *)

	// Function Declaration, 2 Parameter, returns a value 
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0, BOOL,STDAPICALLTYPE,UDLL_SetWriteProtect,void *, int)

	// Function Declaration, 2 Parameter, returns a value 
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0, BOOL,STDAPICALLTYPE,UDLL_GetPublicSectorNum,void *, DWORD *)

	// Function Declaration, 2 Parameter, returns a value 
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0, BOOL,STDAPICALLTYPE,UDLL_GetSecureSectorNum,void *, DWORD *)

	// Function Declaration, 1 Parameter, returns a value 
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1(0, BOOL,STDAPICALLTYPE,UDLL_IsPasswordRegistered,void *)

	// Function Declaration, 2 Parameter, returns nothing
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2_VOID(STDAPICALLTYPE,UDLL_GetHiddenArea1Size,void *, PHIDDEN_CAPACITY)

	// Function Declaration, 4 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_4(0, BOOL, STDAPICALLTYPE,UDLL_WriteHiddenArea1,void *, WORD, WORD, BYTE *)

	// Function Declaration, 4 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_4(0, BOOL, STDAPICALLTYPE,UDLL_ReadHiddenArea1,void *, WORD, WORD, BYTE *)

	// Function Declaration, 2 Parameter, returns nothing
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2_VOID(STDAPICALLTYPE,UDLL_GetHiddenArea2Size,void *, PHIDDEN_CAPACITY)

	// Function Declaration, 4 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_4(0, BOOL, STDAPICALLTYPE,UDLL_WriteHiddenArea2,void *, DWORD, WORD, BYTE *)

	// Function Declaration, 4 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_4(0, BOOL, STDAPICALLTYPE,UDLL_ReadHiddenArea2,void *, DWORD, WORD, BYTE *)

	// Function Declaration, 2 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0, BOOL, STDAPICALLTYPE,UDLL_UpdateISOFileOfCDROMDriver,void *, char *)

	// Function Declaration, 2 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0, BOOL, STDAPICALLTYPE,UDLL_MediaChange,void *, BYTE)

	// Function Declaration, 1 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1(0, BOOL, STDAPICALLTYPE,UDLL_OpenDrive,void *)

	// Function Declaration, 1 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1(0, BOOL, STDAPICALLTYPE,UDLL_CloseDrive,void *)

	// Function Declaration, 5 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_5(0, BOOL, STDAPICALLTYPE,UDLL_ReadSCSICMD,void *, BYTE*, BYTE, DWORD, BYTE*)

	// Function Declaration, 5 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_5(0, BOOL, STDAPICALLTYPE,UDLL_WriteSCSICMD,void *, BYTE*, BYTE, DWORD, BYTE*)

	// Function Declaration, 2 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0, BOOL, STDAPICALLTYPE,UDLL_HideCDROM,void *, BYTE)

	// Function Declaration, 0 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_0(0, BOOL, STDAPICALLTYPE, UDLL_IsUserAdmin)

	// Function Declaration, 3 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_3(0, BOOL, STDAPICALLTYPE, UDLL_GetDriveLetter, void *, BYTE, BYTE*)

	// Function Declaration, 3 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_3(0, BOOL, STDAPICALLTYPE, UDLL_GetLUNDriveLetter, void *, BYTE, BYTE*)

	// Function Declaration, 1 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_1(0, BYTE, STDAPICALLTYPE, UDLL_GetNumberOfDrive, void *)

	// Function Declaration, 2 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0, BOOL, STDAPICALLTYPE, UDLL_SetCurrentDriveNumber, void *, BYTE)

	// Function Declaration, 2 Parameter, returns a value
	//
	// CallingConv, Calling convention of the function
	// FuncName,    Name of the function
	// ParamN       types of the function parameters
	LATELOAD_FUNC_2(0, BOOL, STDAPICALLTYPE, UDLL_ChangeDeviceType, void *, BYTE)

	//test Re-format
	LATELOAD_FUNC_3(0, BOOL, STDAPICALLTYPE, UDLL_ReFormatPart, void *, BYTE, char *)

	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_SetSerialNumber,void *,BYTE *)

	LATELOAD_FUNC_1(0,BOOL,STDAPICALLTYPE,UDLL_ResetDisk,void *)
	
	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_BuildISO,void *,char *,PSrcStruct)
	
	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_CreateInf,void *,char *,char *)

	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_GetDeviceKind,void *, USHORT * , USHORT *)

	LATELOAD_FUNC_1(0,BOOL,STDAPICALLTYPE,UDLL_ChangeLEDOnOFF,void *)

	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_EnableExternalPort,void *, UCHAR)

	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_ChangeVendorProductName,void *,PCHAR, PCHAR)

	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_ChangeVIDPID,void *, WORD, WORD)	

	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_ChangeRevision,void *, UCHAR *)

	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_ChangeVolumeID,void *, UCHAR *)	

	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_OPLEDMode,void *, BYTE, BYTE)	

	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_SimGetDescriptor,void *, BYTE)

	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_GetOSIVersion,void *, PCHAR, DWORD *)

	LATELOAD_FUNC_1(0,BOOL,STDAPICALLTYPE,UDLL_GetWPStatus,void *)

	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_GetDescriptor,void *,PCHAR, PCHAR)

	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_ChangeDescriptor,void *,PCHAR, PCHAR)

	LATELOAD_FUNC_1_VOID(STDAPICALLTYPE,UDLL_RemoveService,void *)

	LATELOAD_FUNC_2(0,DWORD,STDAPICALLTYPE,UDLL_USBDiskPartition,void *,Format_Param *)

	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_GetStartOfArea,void *, DWORD *, DWORD *)

	LATELOAD_FUNC_1(0,BOOL,STDAPICALLTYPE,UDLL_SetDeviceNotReady,void *)
	
	LATELOAD_FUNC_1(0,DWORD,STDAPICALLTYPE,UDLL_SafetyRemoval,void *)

	LATELOAD_FUNC_4(0, BOOL, STDAPICALLTYPE,UDLL_WritePhysicalSectors,void *, DWORD, WORD, BYTE *)

	LATELOAD_FUNC_4(0, BOOL, STDAPICALLTYPE,UDLL_ReadPhysicalSectors,void *, DWORD, WORD, BYTE *)

	LATELOAD_FUNC_2(0, BOOL, STDAPICALLTYPE,UDLL_InitialPWDErrorCounter,void *, BYTE)

	LATELOAD_FUNC_2(0, BOOL, STDAPICALLTYPE,UDLL_DumpCIS,void *, BYTE *)

	LATELOAD_FUNC_2(0, BOOL, STDAPICALLTYPE,UDLL_TempSetWriteProtect,void *, int)

	LATELOAD_FUNC_2(0, BOOL, STDAPICALLTYPE,UDLL_OpenLogicalDrive,void *, BYTE )

	LATELOAD_FUNC_2(0, BOOL, STDAPICALLTYPE,UDLL_CloseLogicalDrive,void * , BYTE )

	LATELOAD_FUNC_5(0, BOOL, STDAPICALLTYPE,UDLL_WriteLogicalSectors,void * , BYTE , DWORD , WORD , BYTE *);
	
	LATELOAD_FUNC_5(0, BOOL, STDAPICALLTYPE,UDLL_ReadLogicalSectors,void *, BYTE , DWORD , WORD , BYTE *)
	
	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_GetRevision,void *, UCHAR *)

	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_GetLibraryVersion,void *,PCHAR)

	LATELOAD_FUNC_2(0,BOOL,STDAPICALLTYPE,UDLL_GetUSBSpeedMode,void *,PUCHAR)

	LATELOAD_FUNC_2(0, BOOL, STDAPICALLTYPE,UDLL_ChangeSetting , void * , pUpdateData_Struct )

	//GPIO
	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_SetGPIOMode,void *, BYTE, BYTE)	

	LATELOAD_FUNC_1(0,BOOL,STDAPICALLTYPE,UDLL_EnableGPIO,void *)

	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_ReadGPIOData,void *, BYTE, BYTE *)
	
	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_WriteGPIOData,void *, BYTE, BYTE )

	LATELOAD_FUNC_1(0, BOOL,STDAPICALLTYPE,UDLL_GetProgressOfUpdateISOFile,void *)

	LATELOAD_FUNC_3(0,BOOL,STDAPICALLTYPE,UDLL_CopyFile,void *, BYTE, char * )



LATELOAD_END_CLASS()


#endif //DLLWRAPPER_H