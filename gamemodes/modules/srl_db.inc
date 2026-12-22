// audit mysql: account storage on MySQL. Replaces Files/Players/<name>.ini and Files/Emails/<mail>.ini.
// The Acc_* functions keep the call shape of the old ini_* API (open -> get/set -> close) so the
// 70+ account call sites stay readable. Reads are synchronous (one row by unique key), writes of the
// online player (SavePlayer) go through mysql_tquery.
#if defined _srl_db_included
	#endinput
#endif
#define _srl_db_included

#define ACC_SLOTS 4
#define ACC_INVALID (-1)

new MySQL:g_SqlHandle = MYSQL_INVALID_HANDLE;

enum E_ACCOUNT_SLOT
{
	bool:E_ACCOUNT_USED,
	Cache:E_ACCOUNT_CACHE,
	E_ACCOUNT_NAME[MAX_PLAYER_NAME + 1]
}
new g_AccountSlots[ACC_SLOTS][E_ACCOUNT_SLOT];

stock DB_Connect()
{
	g_SqlHandle = mysql_connect_file("mysql.ini");
	if (mysql_errno(g_SqlHandle) != 0)
	{
		print("[MySQL] connection failed, check mysql.ini");
		return 0;
	}
	mysql_set_charset("cp1251", g_SqlHandle);
	print("[MySQL] connected");
	return 1;
}

stock DB_Disconnect()
{
	if (g_SqlHandle != MYSQL_INVALID_HANDLE) mysql_close(g_SqlHandle);
	g_SqlHandle = MYSQL_INVALID_HANDLE;
}

// ---- accounts ----------------------------------------------------------------

stock Account_Exists(const name[])
{
	new query[160], rows;
	mysql_format(g_SqlHandle, query, sizeof(query), "SELECT `id` FROM `accounts` WHERE `name` = '%e' LIMIT 1", name);
	new Cache:cachedRow = mysql_query(g_SqlHandle, query);
	cache_get_row_count(rows);
	cache_delete(cachedRow);
	return rows > 0;
}

stock Account_Open(const name[])
{
	new slot = -1;
	for (new i = 0; i < ACC_SLOTS; i++)
	{
		if (!g_AccountSlots[i][E_ACCOUNT_USED]) { slot = i; break; }
	}
	if (slot == -1)
	{
		print("[MySQL] no free account slot");
		return ACC_INVALID;
	}
	new query[160], rows;
	mysql_format(g_SqlHandle, query, sizeof(query), "SELECT * FROM `accounts` WHERE `name` = '%e' LIMIT 1", name);
	new Cache:cachedRow = mysql_query(g_SqlHandle, query);
	cache_get_row_count(rows);
	if (rows < 1)
	{
		cache_delete(cachedRow);
		return ACC_INVALID;
	}
	g_AccountSlots[slot][E_ACCOUNT_USED] = true;
	g_AccountSlots[slot][E_ACCOUNT_CACHE] = cachedRow;
	format(g_AccountSlots[slot][E_ACCOUNT_NAME], MAX_PLAYER_NAME + 1, "%s", name);
	cache_unset_active();
	return slot;
}

stock Account_Insert(const name[])
{
	new query[160];
	mysql_format(g_SqlHandle, query, sizeof(query), "INSERT IGNORE INTO `accounts` (`name`) VALUES ('%e')", name);
	mysql_query(g_SqlHandle, query, false);
	return 1;
}

stock Account_Delete(const name[])
{
	new query[160];
	mysql_format(g_SqlHandle, query, sizeof(query), "DELETE FROM `accounts` WHERE `name` = '%e'", name);
	mysql_query(g_SqlHandle, query, false);
	return 1;
}

stock Account_Rename(const oldname[], const newname[])
{
	new query[200];
	mysql_format(g_SqlHandle, query, sizeof(query), "UPDATE `accounts` SET `name` = '%e' WHERE `name` = '%e'", newname, oldname);
	mysql_query(g_SqlHandle, query, false);
	return 1;
}

stock Account_GetInt(slot, const column[], &destination)
{
	if (slot < 0 || slot >= ACC_SLOTS || !g_AccountSlots[slot][E_ACCOUNT_USED]) return 0;
	cache_set_active(g_AccountSlots[slot][E_ACCOUNT_CACHE]);
	new cellValue;
	if (cache_get_value_name_int(0, column, cellValue)) destination = cellValue;
	cache_unset_active();
	return 1;
}

stock Account_GetFloat(slot, const column[], &Float:destination)
{
	if (slot < 0 || slot >= ACC_SLOTS || !g_AccountSlots[slot][E_ACCOUNT_USED]) return 0;
	cache_set_active(g_AccountSlots[slot][E_ACCOUNT_CACHE]);
	new Float:cellValue;
	if (cache_get_value_name_float(0, column, cellValue)) destination = cellValue;
	cache_unset_active();
	return 1;
}

stock Account_GetString(slot, const column[], destination[], len = sizeof(destination))
{
	if (slot < 0 || slot >= ACC_SLOTS || !g_AccountSlots[slot][E_ACCOUNT_USED]) return 0;
	cache_set_active(g_AccountSlots[slot][E_ACCOUNT_CACHE]);
	cache_get_value_name(0, column, destination, len);
	cache_unset_active();
	return 1;
}

// A change of one field is one small UPDATE (no large buffers): the caller changes only what changed.
stock Account_SetInt(slot, const column[], value)
{
	if (slot < 0 || slot >= ACC_SLOTS || !g_AccountSlots[slot][E_ACCOUNT_USED]) return 0;
	new query[160];
	mysql_format(g_SqlHandle, query, sizeof(query), "UPDATE `accounts` SET `%s` = %i WHERE `name` = '%e'", column, value, g_AccountSlots[slot][E_ACCOUNT_NAME]);
	mysql_tquery(g_SqlHandle, query);
	return 1;
}

stock Account_SetFloat(slot, const column[], Float:value)
{
	if (slot < 0 || slot >= ACC_SLOTS || !g_AccountSlots[slot][E_ACCOUNT_USED]) return 0;
	new query[160];
	mysql_format(g_SqlHandle, query, sizeof(query), "UPDATE `accounts` SET `%s` = %f WHERE `name` = '%e'", column, value, g_AccountSlots[slot][E_ACCOUNT_NAME]);
	mysql_tquery(g_SqlHandle, query);
	return 1;
}

stock Account_SetString(slot, const column[], const value[])
{
	if (slot < 0 || slot >= ACC_SLOTS || !g_AccountSlots[slot][E_ACCOUNT_USED]) return 0;
	new query[420];
	mysql_format(g_SqlHandle, query, sizeof(query), "UPDATE `accounts` SET `%s` = '%e' WHERE `name` = '%e'", column, value, g_AccountSlots[slot][E_ACCOUNT_NAME]);
	mysql_tquery(g_SqlHandle, query);
	return 1;
}

static stock Account_Release(slot)
{
	if (slot < 0 || slot >= ACC_SLOTS || !g_AccountSlots[slot][E_ACCOUNT_USED]) return 0;
	cache_delete(g_AccountSlots[slot][E_ACCOUNT_CACHE]);
	g_AccountSlots[slot][E_ACCOUNT_USED] = false;
	return 1;
}

stock Account_Close(slot) return Account_Release(slot);

// ---- e-mails (one address may be bound to one account) -----------------------

stock Mail_Exists(const mail[])
{
	new query[160], rows;
	mysql_format(g_SqlHandle, query, sizeof(query), "SELECT `email` FROM `emails` WHERE `email` = '%e' LIMIT 1", mail);
	new Cache:cachedRow = mysql_query(g_SqlHandle, query);
	cache_get_row_count(rows);
	cache_delete(cachedRow);
	return rows > 0;
}

stock Mail_Add(const mail[])
{
	new query[160];
	mysql_format(g_SqlHandle, query, sizeof(query), "INSERT IGNORE INTO `emails` (`email`) VALUES ('%e')", mail);
	mysql_query(g_SqlHandle, query, false);
	return 1;
}

stock Mail_Delete(const mail[])
{
	new query[160];
	mysql_format(g_SqlHandle, query, sizeof(query), "DELETE FROM `emails` WHERE `email` = '%e'", mail);
	mysql_query(g_SqlHandle, query, false);
	return 1;
}

// ---- server settings (replaces Settings.ini / g_FactionBank.ini / Materials.ini) --

stock ServerData_GetInt(const key[], &value)
{
	new query[160], rows;
	mysql_format(g_SqlHandle, query, sizeof(query), "SELECT `value` FROM `server_data` WHERE `name` = '%e' LIMIT 1", key);
	new Cache:cachedRow = mysql_query(g_SqlHandle, query);
	cache_get_row_count(rows);
	if (rows > 0) cache_get_value_name_int(0, "value", value);
	cache_delete(cachedRow);
	return rows > 0;
}

stock ServerData_SetInt(const key[], value)
{
	new query[160];
	mysql_format(g_SqlHandle, query, sizeof(query), "REPLACE INTO `server_data` (`name`, `value`) VALUES ('%e', %i)", key, value);
	mysql_tquery(g_SqlHandle, query);
	return 1;
}
