#define STX_HEX					0x02
#define ETX_HEX					0x03
#define EOT_HEX					0x04
#define ENQ_HEX					0x05
#define ACK_HEX					0x06
#define BEL_HEX					0x07
#define DLE_HEX					0x10
#define CR_HEX					0x0d
#define NAK_HEX					0x15
#define EOM_HEX					0x19

#define SZMAXLINE				5000       /* maximum line buffer size */
#define SZTIMEBUF				30         /* buffer size for time */
#define SZMAXFILE				10000000   /* maximum logging file size (10M)*/
#define MIOMLG_SZMAXFILE		100000000  /* mio mlg maximum logging file size (100M)*/
#define RETRIES					 99         /* retrival number */
#define MIOMLG_RETRIES			 99         /* mio mlg retrival number */

/*  아마도 이 정의는 DUMP를 사용하려는 사람은 header에 넣어야 할 것이다. */
#define LINE    1
#define VECTOR  2
#define BUFF    3
#define TKDUMP  4

int lib_isaN(const char *str)
{
	while( *str )
	{
		if( !isdigit(*str++ )) return(0);
	}

	return(1);
}

int lib_isDecimal(const char *str)
{
	while( *str )
	{
		char hex = *str;
		if(!(hex >= 0x30 && hex <= 0x39) && (hex != '.'))
		{
			return (0);
		}
		*str++;
	}

	return(1);
}

void lib_get_dtime(char *dtime)
{
     char d_date[20], d_time[20];
	 time_t     tt;
	 struct tm *stime;

     memset(d_date, 0x00, sizeof(d_date));
     memset(d_time, 0x00, sizeof(d_date));

	 time(&tt);
	 stime = localtime(&tt);

     strftime(d_date, 11, "%Y-%m-%d", stime);
     strftime(d_time, 9, "%H:%M:%S", stime);
     strcpy(dtime, d_date);
	 strcat(dtime, " ");
     strcat(dtime, d_time);
}

