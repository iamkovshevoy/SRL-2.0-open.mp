/*
	SRL - admin/objects
	Редактор объектов
*/
#if defined _srl_admin_objects_included
	#endinput
#endif
#define _srl_admin_objects_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	s_ObjectModel[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_ObjectModel[playerid] = 0;
	return 1;
}

// ----- данные модуля -----
enum E_OBJECT_EDIT {
	Float:E_OBJECT_EDIT_POS_X,
	Float:E_OBJECT_EDIT_POS_Y,
	Float:E_OBJECT_EDIT_POS_Z,
	Float:E_OBJECT_EDIT_ROT_X,
	Float:E_OBJECT_EDIT_ROT_Y,
	Float:E_OBJECT_EDIT_ROT_Z
};
enum E_ATTACHED_OBJECT
{
	E_ATTACH_MODEL,
	E_ATTACH_BONE,
	Float:E_ATTACH_POS_X,
	Float:E_ATTACH_POS_Y,
	Float:E_ATTACH_POS_Z,
	Float:E_ATTACH_ROT_X,
	Float:E_ATTACH_ROT_Y,
	Float:E_ATTACH_ROT_Z,
	Float:E_ATTACH_SCALE_X,
	Float:E_ATTACH_SCALE_Y,
	Float:E_ATTACH_SCALE_Z
}
new g_AttachedObjects[MAX_PLAYERS][MAX_PLAYER_ATTACHED_OBJECTS][E_ATTACHED_OBJECT];
new g_ObjectEdit[E_OBJECT_EDIT];

DialogCreate:ObjectEditor(playerid)
{
	return Dialog_Open(playerid, Dialog:ObjectEditor, DIALOG_STYLE_LIST, "{30C3F0}Редактор объектов:",
		"- Инструкция\n- Создать объект",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:ObjectEditor(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(listitem == 0) Dialog_Show(playerid, Dialog:ObjectHelp);
	if(listitem == 1) Dialog_Open(playerid, Dialog:ObjectCreate, DIALOG_STYLE_INPUT, \
		"Создание объекта", "Введите ID модели объекта для того чтобы его создать\nОбъект появится перед вами, далее вы будете изменять его\n\nМаксимальный ID объекта - 19469", \
		"Создать", BUTTON_BACK);
	return true;
}

DialogResponse:ObjectCreate(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::soe(playerid, "");
	if(!strval(inputtext)) return Dialog_Open(playerid, Dialog:ObjectCreate, DIALOG_STYLE_INPUT, \
		"Создание объекта", "Введите ID модели объекта для того чтобы его создать\nОбъект появится перед вами, далее вы будете изменять его\n\nМаксимальный ID объекта - 19469\n{FF0000}Ошибка: Недопустимое значение!", \
		"Создать", "Назад");
	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);
	new objectId;
	objectId = CreateDynamicObject(strval(inputtext), x+1, y+1, z+1, 0.0,0.0,0.0);
	EditDynamicObject(playerid, objectId);
	s_ObjectModel[playerid] = strval(inputtext);
	return true;
}

DialogCreate:ObjectHelp(playerid)
{
	return Dialog_Open(playerid, Dialog:ObjectHelp, DIALOG_STYLE_MSGBOX, \
		"Инструкция",
		"{FFFFFF}Горячие клавиши:\n\n{008080}Escape {FFFFFF}- чтобы выйти из редактора,\nили выбора объекта\n{008080}Shift {FFFFFF}- чтобы вращать камеру\nво время редактирования",
		\
		"Готово", BUTTON_BACK);
}

DialogResponse:ObjectHelp(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::soe(playerid, "");
	return 1;
}

DialogCreate:ObjectEdited(playerid)
{
	return Dialog_Open(playerid, Dialog:ObjectEdited, DIALOG_STYLE_MSGBOX, "Объект изменён",
		\
				"Желаете ли вы сохранить объект в файл?\n\nФайл с объектами находится в {FFFFFF}scriptfiles/soe/*.txt",
		\
				"Сохранить...", "Отмена");
}

DialogResponse:ObjectEdited(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response) return Dialog_Open(playerid, Dialog:ObjectSaveName, DIALOG_STYLE_INPUT, "Название:", "Введите название текстового документа,\nв который сохранится ваш объект", "Сохранить", BUTTON_CANCEL);
	return 1;
}

DialogResponse:ObjectSaveName(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:ObjectSaveName, DIALOG_STYLE_INPUT, "Название:", "Введите название текстового документа,\nв который сохранится ваш объект", "Сохранить", BUTTON_CANCEL);
	if(!IsSafeFileName(inputtext)) return Dialog_Open(playerid, Dialog:ObjectSaveName, DIALOG_STYLE_INPUT, "Название:", "Имя файла: только латинские буквы, цифры, _ и -", "Ок", "Отмена"); // audit security: the name goes into a file path
	new secondLine[255], string2[128], File: objectFile;
	format(string2, sizeof(string2), "Objects/%s.txt", inputtext);
	objectFile = fopen(string2, io_append);
	if(!objectFile) return SendClientMessage(playerid, CGRADD, "Не удалось открыть файл (есть ли папка scriptfiles/Objects?)");
	format(secondLine, sizeof(secondLine), "CreateObject(%i, %f,%f,%f, %f,%f,%f);\r\n", \
		s_ObjectModel[playerid], g_ObjectEdit[E_OBJECT_EDIT_POS_X],g_ObjectEdit[E_OBJECT_EDIT_POS_Y],g_ObjectEdit[E_OBJECT_EDIT_POS_Z], g_ObjectEdit[E_OBJECT_EDIT_ROT_X],g_ObjectEdit[E_OBJECT_EDIT_ROT_Y],g_ObjectEdit[E_OBJECT_EDIT_ROT_Z]);
	fwrite(objectFile, secondLine);
	fclose(objectFile);
	SendClientMessage(playerid, -1, "Объект сохранён: Objects/%s.txt", inputtext);
	return true;
}

CMD:soe(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return true;
	Dialog_Show(playerid, Dialog:ObjectEditor);
	return true;
}

//Public 33
public OnPlayerEditAttachedObject(playerid, EDIT_RESPONSE:response, index, modelid, boneid, Float:fOffsetX, Float:fOffsetY, Float:fOffsetZ, Float:fRotX, Float:fRotY, Float:fRotZ, Float:fScaleX, Float:fScaleY, Float:fScaleZ) // audit open.mp
{
	new i = index;
	if(response)
	{
		g_AttachedObjects[playerid][index][E_ATTACH_POS_X] = fOffsetX;
		g_AttachedObjects[playerid][index][E_ATTACH_POS_Y] = fOffsetY;
		g_AttachedObjects[playerid][index][E_ATTACH_POS_Z] = fOffsetZ;
		g_AttachedObjects[playerid][index][E_ATTACH_ROT_X] = fRotX;
		g_AttachedObjects[playerid][index][E_ATTACH_ROT_Y] = fRotY;
		g_AttachedObjects[playerid][index][E_ATTACH_ROT_Z] = fRotZ;
		g_AttachedObjects[playerid][index][E_ATTACH_SCALE_X] = fScaleX;
		g_AttachedObjects[playerid][index][E_ATTACH_SCALE_Y] = fScaleY;
		g_AttachedObjects[playerid][index][E_ATTACH_SCALE_Z] = fScaleZ;
		SetPlayerAttachedObject(playerid, index, modelid, boneid, g_AttachedObjects[playerid][i][E_ATTACH_POS_X], g_AttachedObjects[playerid][i][E_ATTACH_POS_Y], g_AttachedObjects[playerid][i][E_ATTACH_POS_Z], g_AttachedObjects[playerid][i][E_ATTACH_ROT_X], g_AttachedObjects[playerid][i][E_ATTACH_ROT_Y], g_AttachedObjects[playerid][i][E_ATTACH_ROT_Z], g_AttachedObjects[playerid][i][E_ATTACH_SCALE_X], g_AttachedObjects[playerid][i][E_ATTACH_SCALE_Y], g_AttachedObjects[playerid][i][E_ATTACH_SCALE_Z]);
		/*new string1[500];
        format(string1, sizeof(string1), "SetPlayerAttachedObject(playerid,%i,%i,%i, %f,%f,%f, %f,%f,%f, %f,%f,%f);\r\n", \
        index,modelid, boneid, ao[playerid][i][E_ATTACH_POS_X], ao[playerid][i][E_ATTACH_POS_Y], ao[playerid][i][E_ATTACH_POS_Z], ao[playerid][i][E_ATTACH_ROT_X], ao[playerid][i][E_ATTACH_ROT_Y], ao[playerid][i][E_ATTACH_ROT_Z], ao[playerid][i][E_ATTACH_SCALE_X], ao[playerid][i][E_ATTACH_SCALE_Y], ao[playerid][i][E_ATTACH_SCALE_Z]);
        SendMe(playerid, CORANGE,string1);*/
	}
	else
	{
		SetPlayerAttachedObject(playerid, index, modelid, boneid, g_AttachedObjects[playerid][i][E_ATTACH_POS_X], g_AttachedObjects[playerid][i][E_ATTACH_POS_Y], g_AttachedObjects[playerid][i][E_ATTACH_POS_Z], g_AttachedObjects[playerid][i][E_ATTACH_ROT_X], g_AttachedObjects[playerid][i][E_ATTACH_ROT_Y], g_AttachedObjects[playerid][i][E_ATTACH_ROT_Z], g_AttachedObjects[playerid][i][E_ATTACH_SCALE_X], g_AttachedObjects[playerid][i][E_ATTACH_SCALE_Y], g_AttachedObjects[playerid][i][E_ATTACH_SCALE_Z]);
	}
	return 1;
}

//Public 50
public OnPlayerEditDynamicObject(playerid, STREAMER_TAG_OBJECT:objectid, response, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz) // audit streamer
{
	if(s_ObjectModel[playerid] !=0)
	{
		if(response == 1)
		{
			Dialog_Show(playerid, Dialog:ObjectEdited);
			g_ObjectEdit[E_OBJECT_EDIT_POS_X] = x;
			g_ObjectEdit[E_OBJECT_EDIT_POS_Y] = y;
			g_ObjectEdit[E_OBJECT_EDIT_POS_Z] = z;
			g_ObjectEdit[E_OBJECT_EDIT_ROT_X] = rx;
			g_ObjectEdit[E_OBJECT_EDIT_ROT_Y] = ry;
			g_ObjectEdit[E_OBJECT_EDIT_ROT_Z] = rz;
		}
	}
}
