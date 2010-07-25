/////////////////
// Normal Version
/*++

Module Name:

	CUSBLIB.h

Abstract:

	Header file for ULIB.lib, which exports functions for access to the 
	USBest USB mass storage devices.

Environment:

    Win32 static library

Revision History:

    01/20/05 : created

--*/

#ifndef _CUSBLIB_H_
#define _CUSBLIB_H_

#include <windows.h>


// GetDeviceState()
#define CUSBDEV_STATUS_LOGIN			0x01
#define CUSBDEV_STATUS_SECURITY_EXIST	0x02
#define CUSBDEV_STATUS_LUN1_EXIST		0x04
#define CUSBDEV_STATUS_AUTORUN_ENABLE	0x08
#define CUSBDEV_STATUS_SWWP				0x10
#define CUSBDEV_STATUS_HWWP				0x20

#define CUSBDEV_NO_DEVICE				0x80

// Format flags
#define QUICK_FORMAT	0x01
#define COMP_FORMAT		0x02

// Boot flags
#define NON_BOOT		0x00
#define ZIP_BOOT		0x01
#define HDD_BOOT		0x02

// Partition flags
#define NON_PARTITION	0x00
#define DUAL_PARTITION	0x01
#define ENABLE_SECURITY 0x02
#define ENABLE_AUTORUN  0x04
#define	UPDATE_HIDDEN	0x08	//2007-0910

typedef struct _Thread_Param
{
	void 	*handle;			// DLL handle
	void	*pwrapper;			// DLL wrapper
	void	*pparam;			// Function parameter
}Thread_Param, *PThread_Param;

typedef struct _Format_Param
{
	UCHAR	Fmt_Flag;				// Format flags
	UCHAR	Boot_Flag;				// Boot flags
	UCHAR	Part_Flag;				// Partition flags
    ULONG	LUN0_Size;				// LUN0 size in MB
    ULONG 	Security_Size;			// Security size in MB
	ULONG	Hidden_Size;			// Hidden size in MB  //2007-0910
	CHAR	password[15];			// 8-bytes password
	CHAR	Hint[128];
	//
	HANDLE hEventCtrl;
}Format_Param, *PFormat_Param;

typedef struct _HIDDEN_CAPACITY
{
    ULONG	startaddr;				// starting addr in hidden area
    ULONG 	sectors;			    // number of sectors in hidden area
}HIDDEN_CAPACITY, *PHIDDEN_CAPACITY;

enum ERROR_CODE_WRITE_ISO
{
	ERROR_FREE = 0,
	ERROR_INVALID_DRIVELETTER,
	ERROR_NOT_CDROM,
	ERROR_NOT_ISO_FILE,
	ERROR_OPEN_FILE,
	ERROR_FILE_SIZE,
	ERROR_ALLOCATE_MEMORY,
	ERROR_READ_FILE,
	ERROR_ACQUIRE_DEVICE_HANDLE,
	ERROR_GET_SYSTEM_TABLES,
	ERROR_ERASE_BLOCK,
	ERROR_UPDATE_ATTRIBUTE,
	ERROR_WRITE_ISO_FILE
};

typedef struct 
{
	char SrcFolder[MAX_PATH];
	char ISOName[MAX_PATH];
	char volID[33];
}SrcStruct, *PSrcStruct;

//*
//typedef struct _VendorData_Struct
#ifdef _URescue
typedef struct _Data_Struct
{
	UCHAR	Pub2Option;					// public area II option
	UCHAR	SecOption;					// security area option
	UCHAR	AutorunOption;				// autorun area option
	UCHAR	CDFSOnly;					// CDFS only
	USHORT	DiskType;					// Device type 
	UCHAR	FATType;					// FAT type
	UCHAR	Pub1FATType;				// Public Area I FAT type
	UCHAR	SecFATType;					// Security Area FAT type
	UCHAR	Pub2FATType;				// Public Area I FAT type
	UCHAR	Pub1VolumeID[11];			// Public Area Disk Volume Label
	UCHAR	Pub2VolumeID[11];			// Public Area Disk Volume Label
	UCHAR	SecVolumeID[11];			// Security Area Disk Volume Label
	UCHAR	Partition;					// create boot partition 
	char	Password[8];				// password
	char	Hint[32];					// password hint
	USHORT	Pub1Blk;					// public area I block number
	USHORT	ExSecBlk;					// security area block number
	char	SysFileDir[MAX_PATH];		// system files folder
	char	SrcFileDir[MAX_PATH];		// source file directory
	char	ISOFile[MAX_PATH];			// ISO file path
	UCHAR	DestructBurn;				// destructive burn
	UINT64	ISOFileBytes;				// ISO file bytes count
	UCHAR	Repair;						// repair option
} Data_Struct, *pData_Struct;
#endif
//*/

#define FMT_SUCCESS 		0
#define FMT_DEV_LOGIN		0x01
#define FMT_SIZE_ERROR		0x02
#define FMT_WRITE_PROTECT 	0x05
#define	FMT_WRITE_UNPROTECT	0xFA
#define	PROG_ERROR			0x07
#define	COPY_FILE_FAIL		0x09
#define PASSWORD_FAIL		0x0A
#define FAIL_COUNT_OVER		0x0B

typedef struct _UpdateData_Struct
{
	DWORD	Flags;			// Update flag
	UCHAR	VendorName[9];
	UCHAR	ProductName[17];
	USHORT	VID;
	USHORT	PID;
	UCHAR	Revision[4];
	UCHAR	VolumeID[11];
	UCHAR	RWCycle;
	UCHAR	Voltage;
	UCHAR	AutoRun;
	UCHAR	SWWP;
	UCHAR	iManufacture[60];
	UCHAR	iProduct[62];	
	UCHAR	SECVolumeID[11];
	UCHAR	LUN1VolumeID[11];
	UCHAR	LEDBlink;
	UCHAR	LEDONOFF;
} UpdateData_Struct, *pUpdateData_Struct;

// Flags definition of _VendorData_Struct
#define	UPVPNAME					0x00000001	// vendor & product name
#define	UPVPID						0x00000002	// VID & PID
#define UPVREVISION					0x00000004	// Revision
#define UPVVOLUME					0x00000008	// Volume name
#define UPDESCRIPTOR				0x00000010	// Descriptor
#define UPRWCYCLE					0x00000020	// RW cycle
#define UPVOLTAGE					0x00000040	// Voltage control
#define UPAUTORUN					0x00000080	// Autorun
#define UPSWWP						0x00000100	// Software WP
#define UPSECVOL					0x00000200	// Volume name
#define UPLUN1VOL					0x00000400	// Volume name
#define UPLEDSETTING				0x00000800  // LED Setting

// Definition for SWWP
#define SWWPALL		0x01
#define SWWPLUN1	0x02
#define SWWPLUN0	0x04  // support in UT163 only
//
//------------------ Base class CUSBDevice declaration --------------------------//
class CUSBDevice
{
public:
	CUSBDevice();
	~CUSBDevice();

protected:
	BYTE	m_dev_tag;
	BYTE	m_max_lun;
	DWORD	m_init_status;

public:
	Format_Param m_param;

	//Return TRUE if the device exists
	BOOL	DeviceExist(); 

	//Return CUSBDEV_STATUS_XXX;
	DWORD	GetDeviceState(); 

	//Get error code for last command;
	DWORD	GetLastError();

	//Return the total sector number of the device
	BOOL	GetTotalSectorNum(DWORD *total_sector_num); 

	//Get device version, this library support version = 5
	BOOL	GetFwVersion(BYTE *fwver);

	//Get the device description
	BOOL	GetDeviceString(BYTE *str_dev); 

	// Get format progress if use "progress bar"
	DWORD GetFormatProgress();

	// Format
	DWORD	Format(Format_Param *param);

	// Flush filesystem buffer
	BOOL FlushFileBuffer();

	// Change password
	BOOL ChangePassword(char *password, char *newpassword, char *hint);

	// Get password hint
	BOOL GetPasswordHint(char *hint);

	// Test password and login(depend on switch_to_security flag)
	BOOL TestPassword(char *password, BOOL switch_to_security);

	//Logout
	BOOL Logout();

	void RefreshFileSystem();

	BOOL GetDeviceID(WORD *nVid, WORD *nPid);

	BOOL GetInquiryString(char *VStr, char *PStr);

	BOOL GetSerialNumber(char *SN);

	BOOL SetWriteProtect(int nstatus);

	BOOL GetPublicSectorNum(DWORD *sector_num);

	BOOL GetSecureSectorNum(DWORD *sector_num);

	BOOL IsPasswordRegistered();

	// Get private area size(physical block 1)
	void GetHiddenArea1Size(PHIDDEN_CAPACITY buffer);

	BOOL WriteHiddenArea1(WORD offset, WORD sectors, BYTE *buffer);

	BOOL ReadHiddenArea1(WORD offset, WORD sectors, BYTE *buffer);

	void GetHiddenArea2Size(PHIDDEN_CAPACITY buffer);

	BOOL WriteHiddenArea2(DWORD offset, WORD sectors, BYTE *buffer);

	BOOL ReadHiddenArea2(DWORD offset, WORD sectors, BYTE *buffer);

	BYTE UpdateISOFileOfCDROMDriver169(char* FileName);

	BYTE UpdateISOFileOfCDROMDriver161(char* FileName);

	BYTE UpdateISOFileOfCDROMDriver(char* FileName);

	//2007-0831 remove MediaChange
#if 0
	BOOL MediaChange(UCHAR inout);
#endif	

	BOOL OpenDrive();

	BOOL CloseDrive();

	BYTE ReadSCSICMD(BYTE* cmdbuf, BYTE cmdlen, DWORD length, BYTE* buffer);

	BYTE WriteSCSICMD(BYTE* cmdbuf, BYTE cmdlen, DWORD length, BYTE* buffer);

	BOOL HideCDROM(UCHAR ucHide);

	BOOL EnableExternalPort(UCHAR ucEnable);

	BOOL GetDriveLetter(BYTE drvtype, BYTE *drv_ID);

	BOOL GetLUNDriveLetter(BYTE lun, BYTE *drv_ID);

	BYTE GetNumberOfDrive();

	BYTE FindMirrorIndex(BYTE *str);

	BOOL SetCurrentDriveNumber(BYTE N);

	BOOL ChangeDeviceType(BYTE devtype);

	BOOL ChangePortType();

	BOOL WriteLogicalSectors(BYTE Lun, DWORD offset, WORD sectors, BYTE *buffer);

	BOOL ReadLogicalSectors(BYTE Lun, DWORD offset, WORD sectors, BYTE *buffer);

	BOOL OpenLogicalDrive(BYTE Lun);

	BOOL CloseLogicalDrive(BYTE Lun);

	BOOL ResetDisk();

	//BOOL ReFormatPart(BYTE Partition);
	BOOL ReFormatPart(BYTE Partition, char *password);

	BOOL UpdateHubPage(BYTE *hub_buffer);

	BOOL SetSerialNumber(char *SN);

	BOOL BuildISO(char *sDestPath,PSrcStruct Src);

	BOOL CreateInf(char *sPath,char *sFileName);

	BOOL GetDeviceKind(USHORT *usDK,USHORT *usDeviceVer);

	BOOL ChangeLEDOnOFF();

	BYTE GetMPInfo(UCHAR *ucData, PCHAR pName);

	BOOL SetGPIOMode(BYTE GPIO, BYTE MODE);

	BOOL EnableGPIO();

	BOOL ReadGPIOData(BYTE GPIO, BYTE *Data);

	BOOL WriteGPIOData(BYTE GPIO, BYTE Data);

	BOOL ChangeVendorProductName(PCHAR pVendorName, PCHAR productName);

	BOOL ChangeVIDPID(WORD nVid, WORD nPid);

	BOOL ChangeRevision(UCHAR *ucRev);

	BOOL ChangeVolumeID(BYTE partition, UCHAR *ucVolumeID);

	BOOL OPLED(BYTE LEDSET_Mode, BYTE LEDOP_Mode);

	BOOL SimGetDescriptor(BYTE num);

	BOOL GetOSIVersion(PCHAR pfilename,DWORD *pdwData);

	//BOOL GetWPStatus();

	BOOL ChangeDescriptor(PCHAR iManufacture, PCHAR iProduct);

	void RemoveService();
	
	BOOL UTCopyFile(BYTE Partition, PCHAR pcFileCopyPath);

	BOOL ChangeSetting(pUpdateData_Struct UpdateData);

	BOOL GetDescriptor(PCHAR iManufacture, PCHAR iProduct);

	BOOL GetFlashParam(BYTE *F_Param);
	BOOL GetFlashTolerance(WORD *pTolerance, WORD *pMaxBlock);	

	BOOL GetRevision(UCHAR *ucRev);
	DWORD USBDiskPartition(Format_Param *param);
	BOOL GetStartOfArea(DWORD *pdwSecureStartSector, DWORD *pdwLUN1StartSector);

	BOOL SetDeviceNotReady();
	BOOL WritePhysicalSectors(DWORD start, WORD sectors, BYTE *buffer);
	BOOL ReadPhysicalSectors(DWORD start, WORD sectors, BYTE *buffer);
	BOOL InitialPWDErrorCounter(BYTE MaxCounter);

	BOOL DumpCIS(BYTE *buffer);
	BOOL TempSetWriteProtect(int nstatus);
	BOOL GetTestString(BYTE *buffer);

	//Get Special Case for booster
	BYTE GetSpecialCase();

	//2007-0816 
	BOOL GetUSBSpeedMode(PUCHAR pMode);

	//2007-0906 
	BOOL SafetyRemoval(void);

	//2007-0926 
	BOOL GetLibraryVersion(PCHAR psVersion);
	DWORD GetProgressOfUpdateISOFile();
	//2007-1017
	BOOL WriteCDROMHiddenArea(DWORD offset, WORD sectors, BYTE *buffer);
	BOOL ReadCDROMHiddenArea(DWORD offset, WORD sectors, BYTE *buffer);

private:
	static BOOL CALLBACK EnumWindowProc(HWND hwnd, LPARAM lParam);
	

};

#endif // _CUSBLIB_H_