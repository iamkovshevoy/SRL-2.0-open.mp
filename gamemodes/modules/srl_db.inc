#if defined _srl_db_included
	#endinput
#endif
#define _srl_db_included

const ACC_SLOTS = 4;
const ACC_INVALID = -1;

new MySQL:sql_handle = MYSQL_INVALID_HANDLE;


static enum E_ACCOUNT_SLOT
{
	bool:as_used,
	Cache:as_cache,
	as_name[MAX_PLAYER_NAME + 1]
}

new account_slots[ACC_SLOTS][E_ACCOUNT_SLOT];



stock DB_Connect()
{
	sql_handle = mysql_connect_file("mysql.ini");

	if(mysql_errno(sql_handle) != 0)
	{
		print("[MySQL] connection failed, check mysql.ini");

		return 0;
	}


	mysql_set_charset("cp1251", sql_handle);
	print("[MySQL] connected");


	return 1;
}


stock DB_Disconnect()
{
	if(sql_handle != MYSQL_INVALID_HANDLE)
		mysql_close(sql_handle);


	sql_handle = MYSQL_INVALID_HANDLE;
}


stock Account_Exists(const name[])
{
	new
		query[160],
		rows;

	mysql_format(sql_handle, query, sizeof query, "SELECT `id` FROM `accounts` WHERE `name` = '%e' LIMIT 1", name);

	new Cache:cached_row = mysql_query(sql_handle, query);

	cache_get_row_count(rows);
	cache_delete(cached_row);

	return rows > 0;
}


stock Account_Open(const name[])
{
	new slot = -1;

	for(new i = 0; i < ACC_SLOTS; i++)
	{
		if(!account_slots[i][as_used])
		{
			slot = i;

			break;
		}
	}


	if(slot == -1)
	{
		print("[MySQL] no free account slot");

		return ACC_INVALID;
	}


	new
		query[160],
		rows;

	mysql_format(sql_handle, query, sizeof query, "SELECT * FROM `accounts` WHERE `name` = '%e' LIMIT 1", name);

	new Cache:cached_row = mysql_query(sql_handle, query);

	cache_get_row_count(rows);

	if(rows < 1)
	{
		cache_delete(cached_row);

		return ACC_INVALID;
	}


	account_slots[slot][as_used] = true;
	account_slots[slot][as_cache] = cached_row;

	format(account_slots[slot][as_name], MAX_PLAYER_NAME + 1, "%s", name);
	cache_unset_active();


	return slot;
}


stock Account_Insert(const name[])
{
	new query[160];

	mysql_format(sql_handle, query, sizeof query, "INSERT IGNORE INTO `accounts` (`name`) VALUES ('%e')", name);
	mysql_query(sql_handle, query, false);

	return 1;
}


stock Account_Delete(const name[])
{
	new query[160];

	mysql_format(sql_handle, query, sizeof query, "DELETE FROM `accounts` WHERE `name` = '%e'", name);
	mysql_query(sql_handle, query, false);

	return 1;
}


stock Account_Rename(const oldname[], const newname[])
{
	new query[200];

	mysql_format(
		sql_handle,
		query,
		sizeof query,
		"UPDATE `accounts` SET `name` = '%e' WHERE `name` = '%e'",
		newname,
		oldname
	);
	mysql_query(sql_handle, query, false);

	return 1;
}


stock Account_GetInt(slot, const column[], &destination)
{
	if(slot < 0 || slot >= ACC_SLOTS || !account_slots[slot][as_used])
		return 0;


	cache_set_active(account_slots[slot][as_cache]);

	new cell_value;

	if(cache_get_value_name_int(0, column, cell_value))
		destination = cell_value;


	cache_unset_active();


	return 1;
}


stock Account_GetFloat(slot, const column[], &Float:destination)
{
	if(slot < 0 || slot >= ACC_SLOTS || !account_slots[slot][as_used])
		return 0;


	cache_set_active(account_slots[slot][as_cache]);

	new Float:cell_value;

	if(cache_get_value_name_float(0, column, cell_value))
		destination = cell_value;


	cache_unset_active();


	return 1;
}


stock Account_GetString(slot, const column[], destination[], len = sizeof destination)
{
	if(slot < 0 || slot >= ACC_SLOTS || !account_slots[slot][as_used])
		return 0;


	cache_set_active(account_slots[slot][as_cache]);
	cache_get_value_name(0, column, destination, len);
	cache_unset_active();


	return 1;
}


stock Account_SetInt(slot, const column[], value)
{
	if(slot < 0 || slot >= ACC_SLOTS || !account_slots[slot][as_used])
		return 0;


	new query[160];

	mysql_format(
		sql_handle,
		query,
		sizeof query,
		"UPDATE `accounts` SET `%s` = %i WHERE `name` = '%e'",
		column,
		value,
		account_slots[slot][as_name]
	);
	mysql_tquery(sql_handle, query);


	return 1;
}


stock Account_SetFloat(slot, const column[], Float:value)
{
	if(slot < 0 || slot >= ACC_SLOTS || !account_slots[slot][as_used])
		return 0;


	new query[160];

	mysql_format(
		sql_handle,
		query,
		sizeof query,
		"UPDATE `accounts` SET `%s` = %f WHERE `name` = '%e'",
		column,
		value,
		account_slots[slot][as_name]
	);
	mysql_tquery(sql_handle, query);


	return 1;
}


stock Account_SetString(slot, const column[], const value[])
{
	if(slot < 0 || slot >= ACC_SLOTS || !account_slots[slot][as_used])
		return 0;


	new query[420];

	mysql_format(
		sql_handle,
		query,
		sizeof query,
		"UPDATE `accounts` SET `%s` = '%e' WHERE `name` = '%e'",
		column,
		value,
		account_slots[slot][as_name]
	);
	mysql_tquery(sql_handle, query);


	return 1;
}


stock Account_Close(slot)
{
	return Account_Release(slot);
}


stock Mail_Exists(const mail[])
{
	new
		query[160],
		rows;

	mysql_format(sql_handle, query, sizeof query, "SELECT `email` FROM `emails` WHERE `email` = '%e' LIMIT 1", mail);

	new Cache:cached_row = mysql_query(sql_handle, query);

	cache_get_row_count(rows);
	cache_delete(cached_row);

	return rows > 0;
}


stock Mail_Add(const mail[])
{
	new query[160];

	mysql_format(sql_handle, query, sizeof query, "INSERT IGNORE INTO `emails` (`email`) VALUES ('%e')", mail);
	mysql_query(sql_handle, query, false);

	return 1;
}


stock Mail_Delete(const mail[])
{
	new query[160];

	mysql_format(sql_handle, query, sizeof query, "DELETE FROM `emails` WHERE `email` = '%e'", mail);
	mysql_query(sql_handle, query, false);

	return 1;
}


stock ServerData_GetInt(const key[], &value)
{
	new
		query[160],
		rows;

	mysql_format(sql_handle, query, sizeof query, "SELECT `value` FROM `server_data` WHERE `name` = '%e' LIMIT 1", key);

	new Cache:cached_row = mysql_query(sql_handle, query);

	cache_get_row_count(rows);

	if(rows > 0)
		cache_get_value_name_int(0, "value", value);


	cache_delete(cached_row);


	return rows > 0;
}


stock ServerData_SetInt(const key[], value)
{
	new query[160];

	mysql_format(
		sql_handle,
		query,
		sizeof query,
		"REPLACE INTO `server_data` (`name`, `value`) VALUES ('%e', %i)",
		key,
		value
	);
	mysql_tquery(sql_handle, query);

	return 1;
}



static stock Account_Release(slot)
{
	if(slot < 0 || slot >= ACC_SLOTS || !account_slots[slot][as_used])
		return 0;


	cache_delete(account_slots[slot][as_cache]);


	account_slots[slot][as_used] = false;


	return 1;
}
