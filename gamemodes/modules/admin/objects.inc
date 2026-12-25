#if defined _srl_admin_objects_included
	#endinput
#endif
#define _srl_admin_objects_included

#include <YSI_Coding\y_hooks>

static object_model[MAX_PLAYERS];


static enum E_OBJECT_EDIT
{
	Float:oe_pos_x,
	Float:oe_pos_y,
	Float:oe_pos_z,
	Float:oe_rot_x,
	Float:oe_rot_y,
	Float:oe_rot_z
}


static enum E_ATTACHED_OBJECT
{
	ao_model,
	ao_bone,
	Float:ao_pos_x,
	Float:ao_pos_y,
	Float:ao_pos_z,
	Float:ao_rot_x,
	Float:ao_rot_y,
	Float:ao_rot_z,
	Float:ao_scale_x,
	Float:ao_scale_y,
	Float:ao_scale_z
}

new attached_objects[MAX_PLAYERS][MAX_PLAYER_ATTACHED_OBJECTS][E_ATTACHED_OBJECT];
new object_edit[E_OBJECT_EDIT];



hook OnPlayerReset(playerid)
{
	object_model[playerid] = 0;

	return 1;
}


public OnPlayerEditAttachedObject(
	playerid,
	EDIT_RESPONSE:response,
	index,
	modelid,
	boneid,
	Float:fOffsetX,
	Float:fOffsetY,
	Float:fOffsetZ,
	Float:fRotX,
	Float:fRotY,
	Float:fRotZ,
	Float:fScaleX,
	Float:fScaleY,
	Float:fScaleZ
)
{
	new i = index;

	if(response)
	{
		attached_objects[playerid][index][ao_pos_x] = fOffsetX;
		attached_objects[playerid][index][ao_pos_y] = fOffsetY;
		attached_objects[playerid][index][ao_pos_z] = fOffsetZ;
		attached_objects[playerid][index][ao_rot_x] = fRotX;
		attached_objects[playerid][index][ao_rot_y] = fRotY;
		attached_objects[playerid][index][ao_rot_z] = fRotZ;
		attached_objects[playerid][index][ao_scale_x] = fScaleX;
		attached_objects[playerid][index][ao_scale_y] = fScaleY;
		attached_objects[playerid][index][ao_scale_z] = fScaleZ;

		SetPlayerAttachedObject(
			playerid,
			index,
			modelid,
			boneid,
			attached_objects[playerid][i][ao_pos_x],
			attached_objects[playerid][i][ao_pos_y],
			attached_objects[playerid][i][ao_pos_z],
			attached_objects[playerid][i][ao_rot_x],
			attached_objects[playerid][i][ao_rot_y],
			attached_objects[playerid][i][ao_rot_z],
			attached_objects[playerid][i][ao_scale_x],
			attached_objects[playerid][i][ao_scale_y],
			attached_objects[playerid][i][ao_scale_z]
		);
	}
	else
	{
		SetPlayerAttachedObject(
			playerid,
			index,
			modelid,
			boneid,
			attached_objects[playerid][i][ao_pos_x],
			attached_objects[playerid][i][ao_pos_y],
			attached_objects[playerid][i][ao_pos_z],
			attached_objects[playerid][i][ao_rot_x],
			attached_objects[playerid][i][ao_rot_y],
			attached_objects[playerid][i][ao_rot_z],
			attached_objects[playerid][i][ao_scale_x],
			attached_objects[playerid][i][ao_scale_y],
			attached_objects[playerid][i][ao_scale_z]
		);
	}

	return 1;
}


public OnPlayerEditDynamicObject(
	playerid,
	STREAMER_TAG_OBJECT:objectid,
	response,
	Float:x,
	Float:y,
	Float:z,
	Float:rx,
	Float:ry,
	Float:rz
)
{
	if(object_model[playerid] != 0)
	{
		if(response == 1)
		{
			Dialog_Show(playerid, Dialog:ObjectEdited);


			object_edit[oe_pos_x] = x;
			object_edit[oe_pos_y] = y;
			object_edit[oe_pos_z] = z;
			object_edit[oe_rot_x] = rx;
			object_edit[oe_rot_y] = ry;
			object_edit[oe_rot_z] = rz;
		}
	}
}



DialogCreate:ObjectEditor(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ObjectEditor,
		DIALOG_STYLE_LIST,
		"{30C3F0}Редактор объектов:",
		"- Инструкция\n- Создать объект",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:ObjectEditor(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(listitem == 0)
		Dialog_Show(playerid, Dialog:ObjectHelp);


	if(listitem == 1)
	{
		Dialog_Open(
			playerid,
			Dialog:ObjectCreate,
			DIALOG_STYLE_INPUT,
			"Создание объекта",
			"Введите ID модели объекта для того чтобы его создать\nОбъект появится перед вами, далее вы будете изменять его\n\nМаксимальный ID объекта - 19469",
			"Создать",
			BUTTON_BACK
		);
	}


	return 1;
}


DialogResponse:ObjectCreate(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::soe(playerid, "");


	if(!strval(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:ObjectCreate,
			DIALOG_STYLE_INPUT,
			"Создание объекта",
			"Введите ID модели объекта для того чтобы его создать\nОбъект появится перед вами, далее вы будете изменять его\n\nМаксимальный ID объекта - 19469\n{FF0000}Ошибка: Недопустимое значение!",
			"Создать",
			"Назад"
		);
	}


	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(playerid, x, y, z);

	new object_id;

	object_id = CreateDynamicObject(strval(inputtext), x + 1, y + 1, z + 1, 0.0, 0.0, 0.0);

	EditDynamicObject(playerid, object_id);


	object_model[playerid] = strval(inputtext);


	return 1;
}


DialogCreate:ObjectHelp(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ObjectHelp,
		DIALOG_STYLE_MSGBOX,
		"Инструкция",
		"{FFFFFF}Горячие клавиши:\n\n{008080}Escape {FFFFFF}- чтобы выйти из редактора,\nили выбора объекта\n{008080}Shift {FFFFFF}- чтобы вращать камеру\nво время редактирования",
		"Готово",
		BUTTON_BACK
	);
}

DialogResponse:ObjectHelp(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::soe(playerid, "");

	return 1;
}


DialogCreate:ObjectEdited(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ObjectEdited,
		DIALOG_STYLE_MSGBOX,
		"Объект изменён",
		"Желаете ли вы сохранить объект в файл?\n\nФайл с объектами находится в {FFFFFF}scriptfiles/soe/*.txt",
		"Сохранить...",
		"Отмена"
	);
}

DialogResponse:ObjectEdited(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		return Dialog_Open(
			playerid,
			Dialog:ObjectSaveName,
			DIALOG_STYLE_INPUT,
			"Название:",
			"Введите название текстового документа,\nв который сохранится ваш объект",
			"Сохранить",
			BUTTON_CANCEL
		);
	}

	return 1;
}


DialogResponse:ObjectSaveName(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:ObjectSaveName,
			DIALOG_STYLE_INPUT,
			"Название:",
			"Введите название текстового документа,\nв который сохранится ваш объект",
			"Сохранить",
			BUTTON_CANCEL
		);
	}


	if(!IsSafeFileName(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:ObjectSaveName,
			DIALOG_STYLE_INPUT,
			"Название:",
			"Имя файла: только латинские буквы, цифры, _ и -",
			"Ок",
			"Отмена"
		);
	}


	new
		second_line[255],
		string2[128],
		File:object_file;

	format(string2, sizeof string2, "Objects/%s.txt", inputtext);


	object_file = fopen(string2, io_append);

	if(!object_file)
		return SendClientMessage(playerid, CGRADD, "Не удалось открыть файл (есть ли папка scriptfiles/Objects?)");


	format(
		second_line,
		sizeof second_line,
		"CreateObject(%i, %f,%f,%f, %f,%f,%f);\r\n",
		object_model[playerid],
		object_edit[oe_pos_x],
		object_edit[oe_pos_y],
		object_edit[oe_pos_z],
		object_edit[oe_rot_x],
		object_edit[oe_rot_y],
		object_edit[oe_rot_z]
	);
	fwrite(object_file, second_line);
	fclose(object_file);
	SendClientMessage(playerid, -1, "Объект сохранён: Objects/%s.txt", inputtext);


	return 1;
}



CMD:soe(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return 1;


	Dialog_Show(playerid, Dialog:ObjectEditor);


	return 1;
}
