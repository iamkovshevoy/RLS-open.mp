// core: log
#if defined _RLS_CORE_LOG_INC
	#endinput
#endif
#define _RLS_CORE_LOG_INC

//----------------------------------------[ Логи ]-------------------------------

stock Log_Money(string[])
{
	new entry[256];

	format(entry, sizeof(entry), "%s\n",string);
	new File:hFile;

	hFile = fopen("logs/logi/money.log", io_append);

	if(!hFile) // no scriptfiles/logs/logi folder
	{
		return;
	}

	fwrite(hFile, entry);
	fclose(hFile);
}


stock Log_Pay(string[])
{
	new entry[256];

	format(entry, sizeof(entry), "%s\n",string);
	new File:hFile;

	hFile = fopen("logs/logi/pay.log", io_append);

	if(!hFile) // no scriptfiles/logs/logi folder
	{
		return;
	}

	fwrite(hFile, entry);
	fclose(hFile);
}


stock Log_Admin(string[])
{
	new entry[256];

	format(entry, sizeof(entry), "%s\n",string);
	new File:hFile;

	hFile = fopen("logs/logi/admin.log", io_append);

	if(!hFile) // no scriptfiles/logs/logi folder
	{
		return;
	}

	fwrite(hFile, entry);
	fclose(hFile);
}
