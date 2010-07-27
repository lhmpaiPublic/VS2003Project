# Microsoft Developer Studio Project File - Name="SVMassanger" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=SVMassanger - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "SVMassanger.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "SVMassanger.mak" CFG="SVMassanger - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "SVMassanger - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "SVMassanger - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "SVMassanger - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /win32
# ADD BASE RSC /l 0x412 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x412 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 winscard.lib /nologo /subsystem:windows /machine:I386 /out:"Release/0001PokoUSB.e"

!ELSEIF  "$(CFG)" == "SVMassanger - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /win32
# ADD BASE RSC /l 0x412 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x412 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 winscard.lib /nologo /subsystem:windows /debug /machine:I386 /out:"Debug/PokoUSB.exe" /pdbtype:sept

!ENDIF 

# Begin Target

# Name "SVMassanger - Win32 Release"
# Name "SVMassanger - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\HoverButton.cpp
# End Source File
# Begin Source File

SOURCE=.\IdPassChage.cpp
# End Source File
# Begin Source File

SOURCE=.\LBListBox.cpp
# End Source File
# Begin Source File

SOURCE=.\PCSCControl.cpp
# End Source File
# Begin Source File

SOURCE=.\Picture.cpp
# End Source File
# Begin Source File

SOURCE=.\PictureEx.cpp
# End Source File
# Begin Source File

SOURCE=.\PinDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PopAutoLoginDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PopCardDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PopCardInfoDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PopCertiGuide.cpp
# End Source File
# Begin Source File

SOURCE=.\PopCustomDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PopHelpDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PopInquiryDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PopPointDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PopSecurityDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PopSecurityOptDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PopupDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\ScardInfo.cpp
# End Source File
# Begin Source File

SOURCE=.\StartDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# Begin Source File

SOURCE=.\SVMassanger.cpp
# End Source File
# Begin Source File

SOURCE=.\SVMassanger.idl
# ADD MTL /h "SVMassanger_i.h" /iid "SVMassanger_i.c" /Oicf
# End Source File
# Begin Source File

SOURCE=.\SVMassanger.rc
# End Source File
# Begin Source File

SOURCE=.\SVMassangerDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\TabLostDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\TabModify.cpp
# End Source File
# Begin Source File

SOURCE=.\TabResist.cpp
# End Source File
# Begin Source File

SOURCE=.\TabResistDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\XTabCtrl.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\HoverButton.h
# End Source File
# Begin Source File

SOURCE=.\IdPassChage.h
# End Source File
# Begin Source File

SOURCE=.\LBListBox.h
# End Source File
# Begin Source File

SOURCE=.\PCSCControl.h
# End Source File
# Begin Source File

SOURCE=.\Picture.h
# End Source File
# Begin Source File

SOURCE=.\PictureEx.h
# End Source File
# Begin Source File

SOURCE=.\PinDlg.h
# End Source File
# Begin Source File

SOURCE=.\PopAutoLoginDlg.h
# End Source File
# Begin Source File

SOURCE=.\PopCardDlg.h
# End Source File
# Begin Source File

SOURCE=.\PopCardInfoDlg.h
# End Source File
# Begin Source File

SOURCE=.\PopCertiGuide.h
# End Source File
# Begin Source File

SOURCE=.\PopCustomDlg.h
# End Source File
# Begin Source File

SOURCE=.\PopHelpDlg.h
# End Source File
# Begin Source File

SOURCE=.\PopInquiryDlg.h
# End Source File
# Begin Source File

SOURCE=.\PopPointDlg.h
# End Source File
# Begin Source File

SOURCE=.\PopSecurityDlg.h
# End Source File
# Begin Source File

SOURCE=.\PopSecurityOptDlg.h
# End Source File
# Begin Source File

SOURCE=.\PopupDlg.h
# End Source File
# Begin Source File

SOURCE=.\Resource.h
# End Source File
# Begin Source File

SOURCE=.\ScardInfo.h
# End Source File
# Begin Source File

SOURCE=.\StartDlg.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\SVMassanger.h
# End Source File
# Begin Source File

SOURCE=.\SVMassangerDlg.h
# End Source File
# Begin Source File

SOURCE=.\TabLostDlg.h
# End Source File
# Begin Source File

SOURCE=.\TabModify.h
# End Source File
# Begin Source File

SOURCE=.\TabResist.h
# End Source File
# Begin Source File

SOURCE=.\TabResistDlg.h
# End Source File
# Begin Source File

SOURCE=.\XTabCtrl.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\001.bmp
# End Source File
# Begin Source File

SOURCE=".\res\070123_PokoUSBPlusMain-1.gif"
# End Source File
# Begin Source File

SOURCE=".\res\070123_PokoUSBPlusMain-2.gif"
# End Source File
# Begin Source File

SOURCE=".\res\070123_PokoUSBPlusMain-3.gif"
# End Source File
# Begin Source File

SOURCE=".\res\070123_PokoUSBPlusMain-4.gif"
# End Source File
# Begin Source File

SOURCE=".\res\070123_PokoUSBPlusMain-5.gif"
# End Source File
# Begin Source File

SOURCE=".\res\070123_PokoUSBPlusMain-6.gif"
# End Source File
# Begin Source File

SOURCE=.\res\1.ico
# End Source File
# Begin Source File

SOURCE=.\res\2.ico
# End Source File
# Begin Source File

SOURCE=.\res\3.ico
# End Source File
# Begin Source File

SOURCE=.\res\4.ico
# End Source File
# Begin Source File

SOURCE=.\res\5.ico
# End Source File
# Begin Source File

SOURCE=.\res\6.ico
# End Source File
# Begin Source File

SOURCE=.\res\7.ico
# End Source File
# Begin Source File

SOURCE=.\res\8.ico
# End Source File
# Begin Source File

SOURCE=.\res\anybiz.ico
# End Source File
# Begin Source File

SOURCE=.\res\anydemo.ico
# End Source File
# Begin Source File

SOURCE=.\res\anyfree.ico
# End Source File
# Begin Source File

SOURCE=.\res\anyqland.bmp
# End Source File
# Begin Source File

SOURCE=.\res\AnyQVer.bmp
# End Source File
# Begin Source File

SOURCE=.\res\anyshare.ico
# End Source File
# Begin Source File

SOURCE=.\res\Autologin.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Autologin1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap10.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\buttoncancel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cancelbutton.bmp
# End Source File
# Begin Source File

SOURCE=.\res\certi2.ico
# End Source File
# Begin Source File

SOURCE=.\res\certiguide.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ceti.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ceti1.ico
# End Source File
# Begin Source File

SOURCE=.\res\ceti2.ico
# End Source File
# Begin Source File

SOURCE=.\res\down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\harrow.cur
# End Source File
# Begin Source File

SOURCE=.\res\help.bmp
# End Source File
# Begin Source File

SOURCE=.\res\homepage.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon1.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon2.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon3.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon4.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon5.ico
# End Source File
# Begin Source File

SOURCE=.\res\incuiry.bmp
# End Source File
# Begin Source File

SOURCE=.\res\main.ico
# End Source File
# Begin Source File

SOURCE=.\res\modifybutton.bmp
# End Source File
# Begin Source File

SOURCE=.\res\okbutton.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pin.bmp
# End Source File
# Begin Source File

SOURCE=.\res\plug1.ico
# End Source File
# Begin Source File

SOURCE=.\res\plug2.ico
# End Source File
# Begin Source File

SOURCE=.\res\plug3.ico
# End Source File
# Begin Source File

SOURCE=.\res\plug4.ico
# End Source File
# Begin Source File

SOURCE=.\res\plug5.ico
# End Source File
# Begin Source File

SOURCE=.\res\pop1.ico
# End Source File
# Begin Source File

SOURCE=.\res\pop2.ico
# End Source File
# Begin Source File

SOURCE=.\res\pop3.ico
# End Source File
# Begin Source File

SOURCE=.\res\pop4.ico
# End Source File
# Begin Source File

SOURCE=.\res\popup.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Quit.bmp
# End Source File
# Begin Source File

SOURCE=.\res\savebutton.bmp
# End Source File
# Begin Source File

SOURCE=.\res\start.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SVMassanger.ico
# End Source File
# Begin Source File

SOURCE=.\res\SVMassanger.rc2
# End Source File
# Begin Source File

SOURCE=.\SVMassanger.rgs
# End Source File
# Begin Source File

SOURCE=.\title.bmp
# End Source File
# Begin Source File

SOURCE=.\res\tmoney.bmp
# End Source File
# Begin Source File

SOURCE=.\res\white.BMP
# End Source File
# Begin Source File

SOURCE=".\res\고객센터.bmp"
# End Source File
# Begin Source File

SOURCE="..\인터넷티머니\고객센터.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\고유번호조회.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\공인인증서.ico"
# End Source File
# Begin Source File

SOURCE=".\res\공인인증서조회.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\도움말.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\애니큐랜드.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\인터넷조회팝업.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\인터넷티머니.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\제휴포인트팝업.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\카드등록팝업.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\카드번호조회.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\컴퓨터보안.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\플러그다운로드.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\플러그도우미.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\화면보호.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\환경설정.bmp"
# End Source File
# End Group
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# End Target
# End Project
# Section SVMassanger : {025E82DC-A400-4C21-9582-82EE7B24630A}
# 	2:17:CLASS: CPictureEx:CPictureEx
# 	2:13:PictureEx.cpp:PictureEx.cpp
# 	2:11:PictureEx.h:PictureEx.h
# 	2:19:Application Include:SVMassanger.h
# End Section
# Section SVMassanger : {6C9BDF9C-4D2C-445C-AA70-01F6D9E7D9CF}
# 	1:25:IDD_DIALOG_POPSECURITYDLG:108
# 	2:16:Resource Include:resource.h
# 	2:21:PopSecurityOptDlg.cpp:PopSecurityOptDlg.cpp
# 	2:19:PopSecurityOptDlg.h:PopSecurityOptDlg.h
# 	2:10:ENUM: enum:enum
# 	2:25:IDD_DIALOG_POPSECURITYDLG:IDD_DIALOG_POPSECURITYDLG
# 	2:25:CLASS: CPopSecurityOptDlg:CPopSecurityOptDlg
# 	2:19:Application Include:SVMassanger.h
# End Section
# Section SVMassanger : {0DC9FF8F-AE87-4ADA-98CB-39D915D00636}
# 	1:19:IDD_DIALOG_CUSTOMER:109
# 	2:16:Resource Include:resource.h
# 	2:19:IDD_DIALOG_CUSTOMER:IDD_DIALOG_CUSTOMER
# 	2:14:PopCustomDlg.h:PopCustomDlg.h
# 	2:10:ENUM: enum:enum
# 	2:16:PopCustomDlg.cpp:PopCustomDlg.cpp
# 	2:20:CLASS: CPopCustomDlg:CPopCustomDlg
# 	2:19:Application Include:SVMassanger.h
# End Section
# Section SVMassanger : {4BF74D33-1D6A-469D-B169-30D4DE0AC45D}
# 	2:10:XTabCtrl.h:XTabCtrl.h
# 	2:16:CLASS: CXTabCtrl:CXTabCtrl
# 	2:12:XTabCtrl.cpp:XTabCtrl.cpp
# 	2:19:Application Include:SVMassanger.h
# End Section
# Section SVMassanger : {89DFB1AF-40F4-4CD5-BE4E-18B75479D7EB}
# 	1:16:IDD_DIALOG_CERTI:105
# 	2:16:Resource Include:resource.h
# 	2:15:PopCertiDlg.cpp:PopCertiDlg.cpp
# 	2:16:IDD_DIALOG_CERTI:IDD_DIALOG_CERTI
# 	2:13:PopCertiDlg.h:PopCertiDlg.h
# 	2:10:ENUM: enum:enum
# 	2:19:CLASS: CPopCertiDlg:CPopCertiDlg
# 	2:19:Application Include:SVMassanger.h
# End Section
# Section SVMassanger : {583F9DA9-5249-4399-924D-004AFD9B6C1C}
# 	1:17:IDD_DIALOG_SCINFO:110
# 	2:16:Resource Include:resource.h
# 	2:17:CLASS: CScardInfo:CScardInfo
# 	2:17:IDD_DIALOG_SCINFO:IDD_DIALOG_SCINFO
# 	2:11:ScardInfo.h:ScardInfo.h
# 	2:10:ENUM: enum:enum
# 	2:13:ScardInfo.cpp:ScardInfo.cpp
# 	2:19:Application Include:SVMassanger.h
# End Section
# Section SVMassanger : {9F3BDC96-5648-4D3E-9A31-52545AF00CBE}
# 	1:18:IDD_DIALOG_HELPDLG:106
# 	2:18:CLASS: CPopHelpDlg:CPopHelpDlg
# 	2:16:Resource Include:resource.h
# 	2:14:PopHelpDlg.cpp:PopHelpDlg.cpp
# 	2:10:ENUM: enum:enum
# 	2:18:IDD_DIALOG_HELPDLG:IDD_DIALOG_HELPDLG
# 	2:19:Application Include:SVMassanger.h
# 	2:12:PopHelpDlg.h:PopHelpDlg.h
# End Section
# Section SVMassanger : {2D2350DB-12EF-41FF-B184-A82F16BCEE62}
# 	1:19:IDD_DIALOG_CARDINFO:111
# 	2:16:Resource Include:resource.h
# 	2:10:ENUM: enum:enum
# 	2:22:CLASS: CPopCardInfoDlg:CPopCardInfoDlg
# 	2:19:IDD_DIALOG_CARDINFO:IDD_DIALOG_CARDINFO
# 	2:16:PopCardInfoDlg.h:PopCardInfoDlg.h
# 	2:19:Application Include:SVMassanger.h
# 	2:18:PopCardInfoDlg.cpp:PopCardInfoDlg.cpp
# End Section
# Section SVMassanger : {5B19674B-8FA3-43F0-BEC7-2DECAC1AAB0C}
# 	2:17:CLASS: CLBListBox:CLBListBox
# 	2:11:LBListBox.h:LBListBox1.h
# 	2:13:LBListBox.cpp:LBListBox1.cpp
# 	2:19:Application Include:SVMassanger.h
# 	2:18:CLASS: CLBListItem:CLBListItem
# End Section
# Section SVMassanger : {22D833D8-C5F5-4FD9-9113-50EEC7626D4B}
# 	1:22:IDD_DIALOG_SECURITYDLG:107
# 	2:16:Resource Include:resource.h
# 	2:10:ENUM: enum:enum
# 	2:22:IDD_DIALOG_SECURITYDLG:IDD_DIALOG_SECURITYDLG
# 	2:18:PopSecurityDlg.cpp:PopSecurityDlg.cpp
# 	2:22:CLASS: CPopSecurityDlg:CPopSecurityDlg
# 	2:19:Application Include:SVMassanger.h
# 	2:16:PopSecurityDlg.h:PopSecurityDlg.h
# End Section
# Section SVMassanger : {27F3CF26-FC0C-4442-A093-5AC4F4B3164E}
# 	2:19:CLASS: CHoverButton:CHoverButton
# 	2:15:HoverButton.cpp:HoverButton.cpp
# 	2:13:HoverButton.h:HoverButton.h
# 	2:19:Application Include:SVMassanger.h
# End Section
# Section SVMassanger : {00000000-0000-0000-0000-000000000000}
# 	1:15:IDR_SVMASSANGER:104
# End Section
# Section SVMassanger : {0F580278-8A65-48A3-B3B3-926057E2BF14}
# 	2:13:PCSCControl.h:PCSCControl.h
# 	2:18:CLASS: PCSCControl:PCSCControl
# 	2:15:PCSCControl.cpp:PCSCControl.cpp
# 	2:19:Application Include:SVMassanger.h
# End Section
# Section SVMassanger : {C71623C6-DD6E-4722-A267-229195B16462}
# 	2:17:CLASS: CLBListBox:CLBListBox
# 	2:11:LBListBox.h:LBListBox.h
# 	2:13:LBListBox.cpp:LBListBox.cpp
# 	2:19:Application Include:SVMassanger.h
# 	2:18:CLASS: CLBListItem:CLBListItem
# End Section
# Section SVMassanger : {7E451E0D-1A7B-4AFB-AE86-D2E1C59F3F09}
# 	2:20:CLASS: CGifAnimation:CGifAnimation
# 	2:16:GifAnimation.cpp:GifAnimation.cpp
# 	2:14:GifAnimation.h:GifAnimation.h
# 	2:19:Application Include:SVMassanger.h
# End Section
# Section SVMassanger : {F681AF6F-4B53-4051-B047-50659B437358}
# 	2:9:Picture.h:Picture.h
# 	2:11:Picture.cpp:Picture.cpp
# 	2:15:CLASS: CPicture:CPicture
# 	2:19:Application Include:SVMassanger.h
# End Section
# Section SVMassanger : {1A4C110C-14C1-4AED-8879-5250F04B97CB}
# 	2:15:IdPassChage.cpp:IdPassChage.cpp
# 	2:13:IdPassChage.h:IdPassChage.h
# 	2:18:CLASS: IdPassChage:IdPassChage
# 	2:19:Application Include:SVMassanger.h
# End Section
