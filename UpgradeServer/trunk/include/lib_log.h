#include <io.h>
#include <direct.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int wrt_logfile(char *sFormat, ...)
{
	va_list		ap;
	char		sBuf[4096];

	char	wrt_buff[4096+1];
	char	wrt_file[100];
	
	int		file;

    long    timeval;
    time_t  t;
    struct  tm *tm;

	va_start(ap, sFormat); 
	vsprintf(sBuf, sFormat, ap);
	va_end(ap);

    t = time(NULL);
    tm = localtime(&t);
    time( &timeval );

	memset(wrt_file, 0x00, sizeof(wrt_file));
	sprintf(wrt_file, ".\\log\\LOG%04d%02d%02d.log", 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday);

	_mkdir((char *)".\\log");

	if((file = _open((char *)wrt_file, _O_WRONLY | _O_CREAT, _S_IREAD | _S_IWRITE | _O_TEXT)) < 0)
	{
		return (-1);
	}

	_lseek(file, 0L, SEEK_END);
	memset(wrt_buff, 0x00, sizeof(wrt_buff));
    sprintf(wrt_buff, "%04d-%02d-%02d %02d:%02d:%02d %s\n", 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday, 
															tm->tm_hour, tm->tm_min, tm->tm_sec,
															sBuf);

	_write(file, wrt_buff, strlen(wrt_buff));
	_close(file);

	return(0);
}

void WrieAddLog()
{
	////////////////////////////////////
	/// IP log File Write
	///////////////////////////////////
	CTime date;
	CString strdate = "", temp, year, month, day;
	extern CString strIPAddr;
	extern CString cooper;
	
	date = CTime::GetCurrentTime();

	year.Format("%4d", date.GetYear());
	month.Format("%02d", date.GetMonth());
	day.Format("%02d", date.GetDay());

	strdate = year + month + day;

	year.Format("%02d", date.GetHour());
	month.Format("%02d", date.GetMinute());
	day.Format("%02d", date.GetSecond());

	FILE *stream;
	stream = fopen("IpLOG\\" + strdate + " IPLOG.log", "a");
	fwrite( "[" + strIPAddr + "]" + " " + "[" + year + ":" + month + ":" + day + "]" + " " + "[" + cooper + "]" + "\n", sizeof(char), strlen(strIPAddr) + 22, stream );
	fclose(stream);
}