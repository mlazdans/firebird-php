/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 7c65afc5decc13016a99f6c32f4940e568275aae */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FireBird_get_client_version, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FireBird_get_client_major_version, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_FireBird_get_client_minor_version arginfo_FireBird_get_client_major_version

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Transaction_start, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Transaction_commit arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Transaction_commit_ret arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Transaction_rollback arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Transaction_rollback_ret arginfo_class_FireBird_Transaction_start

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_FireBird_Database___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Database_connect, 0, 1, FireBird\\Database, 0)
	ZEND_ARG_OBJ_INFO(0, args, FireBird\\Connect_Args, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Database_pconnect arginfo_class_FireBird_Database_connect

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Database_create, 0, 1, FireBird\\Database, 0)
	ZEND_ARG_OBJ_INFO(0, args, FireBird\\Create_Args, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Database_execute_create, 0, 1, FireBird\\Database, 0)
	ZEND_ARG_TYPE_INFO(0, sql, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Database_start_transaction, 0, 0, FireBird\\Database_Transaction, 0)
	ZEND_ARG_OBJ_INFO(0, tb, FireBird\\Transaction_Builder, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Database_prepare, 0, 2, FireBird\\Statement, 0)
	ZEND_ARG_OBJ_INFO(0, transaction, FireBird\\Queryable, 0)
	ZEND_ARG_TYPE_INFO(0, sql, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Database_prepare_scrollable, 0, 2, FireBird\\Scrollable, 0)
	ZEND_ARG_OBJ_INFO(0, transaction, FireBird\\Queryable, 0)
	ZEND_ARG_TYPE_INFO(0, sql, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Database_new_transaction, 0, 0, FireBird\\Database_Transaction, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Database_get_info, 0, 0, FireBird\\Db_Info, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Database_disconnect arginfo_class_FireBird_Transaction_start

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Database_ping, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Database_is_persistent arginfo_class_FireBird_Database_ping

#define arginfo_class_FireBird_Database_drop arginfo_class_FireBird_Transaction_start

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Database_on_event, 0, 2, FireBird\\Event, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, f, IS_CALLABLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Database_consume_events arginfo_FireBird_get_client_major_version

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Database_wait_events, 0, 0, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeout_ms, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Database_reconnect_transaction, 0, 1, FireBird\\Database_Transaction, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Database_get_limbo_transactions, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, max_count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Dtc_new_transaction, 0, 1, FireBird\\Distributed_Transaction, 0)
	ZEND_ARG_OBJ_INFO(0, database, FireBird\\Database, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, builder, FireBird\\Transaction_Builder, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Dtc_start arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Dtc_commit arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Dtc_commit_ret arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Dtc_rollback arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Dtc_rollback_ret arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Dtc_prepare_2pc arginfo_class_FireBird_Transaction_start

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Queryable_query, 0, 1, FireBird\\Statement, 0)
	ZEND_ARG_TYPE_INFO(0, sql, IS_STRING, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, bind_args, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Queryable_prepare, 0, 1, FireBird\\Statement, 0)
	ZEND_ARG_TYPE_INFO(0, sql, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Queryable_open_scrollable, 0, 1, FireBird\\Scrollable, 0)
	ZEND_ARG_TYPE_INFO(0, sql, IS_STRING, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, bind_args, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Queryable_prepare_scrollable, 0, 1, FireBird\\Scrollable, 0)
	ZEND_ARG_TYPE_INFO(0, sql, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Queryable_open_blob, 0, 1, FireBird\\Blob, 0)
	ZEND_ARG_OBJ_INFO(0, id, FireBird\\Blob_Id, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Queryable_create_blob, 0, 0, FireBird\\Blob, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Queryable_execute, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, sql, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Queryable_get_info, 0, 0, FireBird\\Transaction_Info, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Distributed_Transaction___construct arginfo_class_FireBird_Database___construct

#define arginfo_class_FireBird_Database_Transaction___construct arginfo_class_FireBird_Database___construct

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Database_Transaction_start, 0, 0, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, builder, FireBird\\Transaction_Builder, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Database_Transaction_commit arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Database_Transaction_commit_ret arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Database_Transaction_rollback arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Database_Transaction_rollback_ret arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Database_Transaction_prepare_2pc arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Statement___construct arginfo_class_FireBird_Database___construct

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Statement_fetch_object, 0, 0, IS_OBJECT, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Statement_fetch_array, 0, 0, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Statement_fetch_row arginfo_class_FireBird_Statement_fetch_array

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Statement_set_fetch_flags, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, flags, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Statement_execute, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, transaction, FireBird\\Queryable, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, bind_args, IS_MIXED, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Statement_close_cursor arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Statement_free arginfo_class_FireBird_Transaction_start

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Statement_get_var_info_in, 0, 1, FireBird\\Var_Info, 0)
	ZEND_ARG_TYPE_INFO(0, num, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Statement_get_var_info_out arginfo_class_FireBird_Statement_get_var_info_in

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Statement_get_statistics, 0, 0, FireBird\\Statement_Statistics, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Statement_get_plan, 0, 0, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, detailed, _IS_BOOL, 0, "true")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Statement_set_timeout, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, ms, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Statement_get_timeout arginfo_FireBird_get_client_major_version

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Statement_create_batch, 0, 0, FireBird\\Batch, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, args, FireBird\\Batch_Args, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Statement_set_name, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Batch___construct arginfo_class_FireBird_Database___construct

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Batch_add, 0, 0, IS_VOID, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, bind_args, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Batch_add_array, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, rows, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Batch_execute, 0, 1, FireBird\\Batch_Result, 0)
	ZEND_ARG_OBJ_INFO(0, transaction, FireBird\\Queryable, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Batch_cancel arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Batch_free arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Scrollable___construct arginfo_class_FireBird_Database___construct

#define arginfo_class_FireBird_Scrollable_execute arginfo_class_FireBird_Statement_execute

#define arginfo_class_FireBird_Scrollable_set_fetch_flags arginfo_class_FireBird_Statement_set_fetch_flags

#define arginfo_class_FireBird_Scrollable_fetch_next arginfo_class_FireBird_Statement_fetch_object

#define arginfo_class_FireBird_Scrollable_fetch_prior arginfo_class_FireBird_Statement_fetch_object

#define arginfo_class_FireBird_Scrollable_fetch_first arginfo_class_FireBird_Statement_fetch_object

#define arginfo_class_FireBird_Scrollable_fetch_last arginfo_class_FireBird_Statement_fetch_object

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Scrollable_fetch_absolute, 0, 1, IS_OBJECT, 1)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Scrollable_fetch_relative, 0, 1, IS_OBJECT, 1)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Scrollable_is_bof arginfo_class_FireBird_Database_ping

#define arginfo_class_FireBird_Scrollable_is_eof arginfo_class_FireBird_Database_ping

#define arginfo_class_FireBird_Scrollable_count arginfo_FireBird_get_client_major_version

#define arginfo_class_FireBird_Scrollable_close arginfo_class_FireBird_Transaction_start

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_FireBird_Blob___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, transaction, FireBird\\Queryable, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Blob_id, 0, 0, FireBird\\Blob_Id, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Blob_create arginfo_class_FireBird_Transaction_start

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Blob_open, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, id, FireBird\\Blob_Id, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Blob_close arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Blob_cancel arginfo_class_FireBird_Transaction_start

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Blob_get, 0, 0, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, max_len, IS_LONG, 0, "0")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Blob_put, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Blob_seek, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, mode, FireBird\\Blob_Seek, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Event___construct arginfo_class_FireBird_Database___construct

#define arginfo_class_FireBird_Event_cancel arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Service___construct arginfo_class_FireBird_Database___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Service_connect, 0, 1, FireBird\\Service, 0)
	ZEND_ARG_OBJ_INFO(0, args, FireBird\\Service_Connect_Args, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Service_disconnect arginfo_class_FireBird_Transaction_start

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Service_get_server_info, 0, 0, FireBird\\Server_Info, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Service_get_db_info, 0, 0, FireBird\\Server_Db_Info, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_backup, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, dbname, IS_STRING, 0)
	ZEND_ARG_INFO(0, stream)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, options, IS_LONG, 0, "0")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_restore, 0, 2, IS_VOID, 0)
	ZEND_ARG_INFO(0, stream)
	ZEND_ARG_TYPE_INFO(0, dbname, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, options, IS_LONG, 0, "0")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, progress, IS_CALLABLE, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_backup_on_server, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, dbname, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, bkp_file, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, options, IS_LONG, 0, "0")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, progress, IS_CALLABLE, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_restore_on_server, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, bkp_file, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, dbname, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, options, IS_LONG, 0, "0")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, progress, IS_CALLABLE, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_shutdown, 0, 3, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, dbname, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, method, FireBird\\Shutdown_Method, 0)
	ZEND_ARG_TYPE_INFO(0, timeout, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, mode, FireBird\\Shutdown_Mode, 0, "FireBird\\Shutdown_Mode::Multi")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_online, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, dbname, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, mode, FireBird\\Online_Mode, 0, "FireBird\\Online_Mode::Normal")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_set_page_buffers, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, dbname, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, buffers, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_set_sweep_interval, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, dbname, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, interval, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_set_write_mode, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, dbname, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, mode, FireBird\\Write_Mode, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_set_access_mode, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, dbname, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, mode, FireBird\\Access_Mode, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_sweep, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, dbname, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_get_server_log, 0, 1, IS_VOID, 0)
	ZEND_ARG_INFO(0, stream)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Service_get_server_log_lines, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, line, IS_CALLABLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Transaction_Builder___construct arginfo_class_FireBird_Database___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Transaction_Builder_read_only, 0, 0, FireBird\\Transaction_Builder, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, enable, _IS_BOOL, 0, "true")
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Transaction_Builder_ignore_limbo arginfo_class_FireBird_Transaction_Builder_read_only

#define arginfo_class_FireBird_Transaction_Builder_auto_commit arginfo_class_FireBird_Transaction_Builder_read_only

#define arginfo_class_FireBird_Transaction_Builder_no_auto_undo arginfo_class_FireBird_Transaction_Builder_read_only

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Transaction_Builder_wait, 0, 0, FireBird\\Transaction_Builder, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, lock_timeout, IS_LONG, 0, "-1")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Transaction_Builder_reserving_table, 0, 1, FireBird\\Transaction_Builder, 0)
	ZEND_ARG_TYPE_INFO(0, table, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, mode, IS_LONG, 0, "FireBird\\Transaction_Builder::SHARED_READ")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Transaction_Builder_isolation_snapshot, 0, 0, FireBird\\Transaction_Builder, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, at_number, IS_LONG, 0, "0")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Transaction_Builder_isolation_snapshot_table_stability, 0, 0, FireBird\\Transaction_Builder, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FireBird_Transaction_Builder_isolation_read_committed_record_version arginfo_class_FireBird_Transaction_Builder_isolation_snapshot_table_stability

#define arginfo_class_FireBird_Transaction_Builder_isolation_read_committed_no_record_version arginfo_class_FireBird_Transaction_Builder_isolation_snapshot_table_stability

#define arginfo_class_FireBird_Transaction_Builder_isolation_read_committed_read_consistency arginfo_class_FireBird_Transaction_Builder_isolation_snapshot_table_stability

#define arginfo_class_FireBird_Transaction_Builder_dump_state arginfo_class_FireBird_Transaction_start

#define arginfo_class_FireBird_Blob_Id___construct arginfo_class_FireBird_Database___construct

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FireBird_Blob_Id___toString, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_FireBird_Blob_Id_from_str, 0, 1, FireBird\\Blob_Id, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(FireBird_get_client_version);
ZEND_FUNCTION(FireBird_get_client_major_version);
ZEND_FUNCTION(FireBird_get_client_minor_version);
ZEND_METHOD(FireBird_Database, __construct);
ZEND_METHOD(FireBird_Database, connect);
ZEND_METHOD(FireBird_Database, pconnect);
ZEND_METHOD(FireBird_Database, create);
ZEND_METHOD(FireBird_Database, execute_create);
ZEND_METHOD(FireBird_Database, start_transaction);
ZEND_METHOD(FireBird_Database, prepare);
ZEND_METHOD(FireBird_Database, prepare_scrollable);
ZEND_METHOD(FireBird_Database, new_transaction);
ZEND_METHOD(FireBird_Database, get_info);
ZEND_METHOD(FireBird_Database, disconnect);
ZEND_METHOD(FireBird_Database, ping);
ZEND_METHOD(FireBird_Database, is_persistent);
ZEND_METHOD(FireBird_Database, drop);
ZEND_METHOD(FireBird_Database, on_event);
ZEND_METHOD(FireBird_Database, consume_events);
ZEND_METHOD(FireBird_Database, wait_events);
ZEND_METHOD(FireBird_Database, reconnect_transaction);
ZEND_METHOD(FireBird_Database, get_limbo_transactions);
ZEND_METHOD(FireBird_Dtc, new_transaction);
ZEND_METHOD(FireBird_Dtc, start);
ZEND_METHOD(FireBird_Dtc, commit);
ZEND_METHOD(FireBird_Dtc, commit_ret);
ZEND_METHOD(FireBird_Dtc, rollback);
ZEND_METHOD(FireBird_Dtc, rollback_ret);
ZEND_METHOD(FireBird_Dtc, prepare_2pc);
ZEND_METHOD(FireBird_Queryable, query);
ZEND_METHOD(FireBird_Queryable, prepare);
ZEND_METHOD(FireBird_Queryable, open_scrollable);
ZEND_METHOD(FireBird_Queryable, prepare_scrollable);
ZEND_METHOD(FireBird_Queryable, open_blob);
ZEND_METHOD(FireBird_Queryable, create_blob);
ZEND_METHOD(FireBird_Queryable, execute);
ZEND_METHOD(FireBird_Queryable, get_info);
ZEND_METHOD(FireBird_Distributed_Transaction, __construct);
ZEND_METHOD(FireBird_Database_Transaction, __construct);
ZEND_METHOD(FireBird_Database_Transaction, start);
ZEND_METHOD(FireBird_Database_Transaction, commit);
ZEND_METHOD(FireBird_Database_Transaction, commit_ret);
ZEND_METHOD(FireBird_Database_Transaction, rollback);
ZEND_METHOD(FireBird_Database_Transaction, rollback_ret);
ZEND_METHOD(FireBird_Database_Transaction, prepare_2pc);
ZEND_METHOD(FireBird_Statement, __construct);
ZEND_METHOD(FireBird_Statement, fetch_object);
ZEND_METHOD(FireBird_Statement, fetch_array);
ZEND_METHOD(FireBird_Statement, fetch_row);
ZEND_METHOD(FireBird_Statement, set_fetch_flags);
ZEND_METHOD(FireBird_Statement, execute);
ZEND_METHOD(FireBird_Statement, close_cursor);
ZEND_METHOD(FireBird_Statement, free);
ZEND_METHOD(FireBird_Statement, get_var_info_in);
ZEND_METHOD(FireBird_Statement, get_var_info_out);
ZEND_METHOD(FireBird_Statement, get_statistics);
ZEND_METHOD(FireBird_Statement, get_plan);
ZEND_METHOD(FireBird_Statement, set_timeout);
ZEND_METHOD(FireBird_Statement, get_timeout);
ZEND_METHOD(FireBird_Statement, create_batch);
ZEND_METHOD(FireBird_Statement, set_name);
ZEND_METHOD(FireBird_Batch, __construct);
ZEND_METHOD(FireBird_Batch, add);
ZEND_METHOD(FireBird_Batch, add_array);
ZEND_METHOD(FireBird_Batch, execute);
ZEND_METHOD(FireBird_Batch, cancel);
ZEND_METHOD(FireBird_Batch, free);
ZEND_METHOD(FireBird_Scrollable, __construct);
ZEND_METHOD(FireBird_Scrollable, execute);
ZEND_METHOD(FireBird_Scrollable, set_fetch_flags);
ZEND_METHOD(FireBird_Scrollable, fetch_next);
ZEND_METHOD(FireBird_Scrollable, fetch_prior);
ZEND_METHOD(FireBird_Scrollable, fetch_first);
ZEND_METHOD(FireBird_Scrollable, fetch_last);
ZEND_METHOD(FireBird_Scrollable, fetch_absolute);
ZEND_METHOD(FireBird_Scrollable, fetch_relative);
ZEND_METHOD(FireBird_Scrollable, is_bof);
ZEND_METHOD(FireBird_Scrollable, is_eof);
ZEND_METHOD(FireBird_Scrollable, count);
ZEND_METHOD(FireBird_Scrollable, close);
ZEND_METHOD(FireBird_Blob, __construct);
ZEND_METHOD(FireBird_Blob, id);
ZEND_METHOD(FireBird_Blob, create);
ZEND_METHOD(FireBird_Blob, open);
ZEND_METHOD(FireBird_Blob, close);
ZEND_METHOD(FireBird_Blob, cancel);
ZEND_METHOD(FireBird_Blob, get);
ZEND_METHOD(FireBird_Blob, put);
ZEND_METHOD(FireBird_Blob, seek);
ZEND_METHOD(FireBird_Event, __construct);
ZEND_METHOD(FireBird_Event, cancel);
ZEND_METHOD(FireBird_Service, __construct);
ZEND_METHOD(FireBird_Service, connect);
ZEND_METHOD(FireBird_Service, disconnect);
ZEND_METHOD(FireBird_Service, get_server_info);
ZEND_METHOD(FireBird_Service, get_db_info);
ZEND_METHOD(FireBird_Service, backup);
ZEND_METHOD(FireBird_Service, restore);
ZEND_METHOD(FireBird_Service, backup_on_server);
ZEND_METHOD(FireBird_Service, restore_on_server);
ZEND_METHOD(FireBird_Service, shutdown);
ZEND_METHOD(FireBird_Service, online);
ZEND_METHOD(FireBird_Service, set_page_buffers);
ZEND_METHOD(FireBird_Service, set_sweep_interval);
ZEND_METHOD(FireBird_Service, set_write_mode);
ZEND_METHOD(FireBird_Service, set_access_mode);
ZEND_METHOD(FireBird_Service, sweep);
ZEND_METHOD(FireBird_Service, get_server_log);
ZEND_METHOD(FireBird_Service, get_server_log_lines);
ZEND_METHOD(FireBird_Transaction_Builder, __construct);
ZEND_METHOD(FireBird_Transaction_Builder, read_only);
ZEND_METHOD(FireBird_Transaction_Builder, ignore_limbo);
ZEND_METHOD(FireBird_Transaction_Builder, auto_commit);
ZEND_METHOD(FireBird_Transaction_Builder, no_auto_undo);
ZEND_METHOD(FireBird_Transaction_Builder, wait);
ZEND_METHOD(FireBird_Transaction_Builder, reserving_table);
ZEND_METHOD(FireBird_Transaction_Builder, isolation_snapshot);
ZEND_METHOD(FireBird_Transaction_Builder, isolation_snapshot_table_stability);
ZEND_METHOD(FireBird_Transaction_Builder, isolation_read_committed_record_version);
ZEND_METHOD(FireBird_Transaction_Builder, isolation_read_committed_no_record_version);
ZEND_METHOD(FireBird_Transaction_Builder, isolation_read_committed_read_consistency);
ZEND_METHOD(FireBird_Transaction_Builder, dump_state);
ZEND_METHOD(FireBird_Blob_Id, __construct);
ZEND_METHOD(FireBird_Blob_Id, __toString);
ZEND_METHOD(FireBird_Blob_Id, from_str);

static const zend_function_entry ext_functions[] = {
	ZEND_RAW_FENTRY(ZEND_NS_NAME("FireBird", "get_client_version"), zif_FireBird_get_client_version, arginfo_FireBird_get_client_version, 0, NULL, NULL)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("FireBird", "get_client_major_version"), zif_FireBird_get_client_major_version, arginfo_FireBird_get_client_major_version, 0, NULL, NULL)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("FireBird", "get_client_minor_version"), zif_FireBird_get_client_minor_version, arginfo_FireBird_get_client_minor_version, 0, NULL, NULL)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Transaction_methods[] = {
	ZEND_RAW_FENTRY("start", NULL, arginfo_class_FireBird_Transaction_start, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
	ZEND_RAW_FENTRY("commit", NULL, arginfo_class_FireBird_Transaction_commit, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
	ZEND_RAW_FENTRY("commit_ret", NULL, arginfo_class_FireBird_Transaction_commit_ret, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
	ZEND_RAW_FENTRY("rollback", NULL, arginfo_class_FireBird_Transaction_rollback, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
	ZEND_RAW_FENTRY("rollback_ret", NULL, arginfo_class_FireBird_Transaction_rollback_ret, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Database_methods[] = {
	ZEND_ME(FireBird_Database, __construct, arginfo_class_FireBird_Database___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FireBird_Database, connect, arginfo_class_FireBird_Database_connect, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(FireBird_Database, pconnect, arginfo_class_FireBird_Database_pconnect, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(FireBird_Database, create, arginfo_class_FireBird_Database_create, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(FireBird_Database, execute_create, arginfo_class_FireBird_Database_execute_create, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(FireBird_Database, start_transaction, arginfo_class_FireBird_Database_start_transaction, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, prepare, arginfo_class_FireBird_Database_prepare, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, prepare_scrollable, arginfo_class_FireBird_Database_prepare_scrollable, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, new_transaction, arginfo_class_FireBird_Database_new_transaction, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, get_info, arginfo_class_FireBird_Database_get_info, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, disconnect, arginfo_class_FireBird_Database_disconnect, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, ping, arginfo_class_FireBird_Database_ping, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, is_persistent, arginfo_class_FireBird_Database_is_persistent, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, drop, arginfo_class_FireBird_Database_drop, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, on_event, arginfo_class_FireBird_Database_on_event, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, consume_events, arginfo_class_FireBird_Database_consume_events, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, wait_events, arginfo_class_FireBird_Database_wait_events, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, reconnect_transaction, arginfo_class_FireBird_Database_reconnect_transaction, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database, get_limbo_transactions, arginfo_class_FireBird_Database_get_limbo_transactions, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Dtc_methods[] = {
	ZEND_ME(FireBird_Dtc, new_transaction, arginfo_class_FireBird_Dtc_new_transaction, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Dtc, start, arginfo_class_FireBird_Dtc_start, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Dtc, commit, arginfo_class_FireBird_Dtc_commit, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Dtc, commit_ret, arginfo_class_FireBird_Dtc_commit_ret, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Dtc, rollback, arginfo_class_FireBird_Dtc_rollback, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Dtc, rollback_ret, arginfo_class_FireBird_Dtc_rollback_ret, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Dtc, prepare_2pc, arginfo_class_FireBird_Dtc_prepare_2pc, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Queryable_methods[] = {
	ZEND_ME(FireBird_Queryable, query, arginfo_class_FireBird_Queryable_query, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Queryable, prepare, arginfo_class_FireBird_Queryable_prepare, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Queryable, open_scrollable, arginfo_class_FireBird_Queryable_open_scrollable, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Queryable, prepare_scrollable, arginfo_class_FireBird_Queryable_prepare_scrollable, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Queryable, open_blob, arginfo_class_FireBird_Queryable_open_blob, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Queryable, create_blob, arginfo_class_FireBird_Queryable_create_blob, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Queryable, execute, arginfo_class_FireBird_Queryable_execute, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Queryable, get_info, arginfo_class_FireBird_Queryable_get_info, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Distributed_Transaction_methods[] = {
	ZEND_ME(FireBird_Distributed_Transaction, __construct, arginfo_class_FireBird_Distributed_Transaction___construct, ZEND_ACC_PRIVATE)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Database_Transaction_methods[] = {
	ZEND_ME(FireBird_Database_Transaction, __construct, arginfo_class_FireBird_Database_Transaction___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FireBird_Database_Transaction, start, arginfo_class_FireBird_Database_Transaction_start, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database_Transaction, commit, arginfo_class_FireBird_Database_Transaction_commit, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database_Transaction, commit_ret, arginfo_class_FireBird_Database_Transaction_commit_ret, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database_Transaction, rollback, arginfo_class_FireBird_Database_Transaction_rollback, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database_Transaction, rollback_ret, arginfo_class_FireBird_Database_Transaction_rollback_ret, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Database_Transaction, prepare_2pc, arginfo_class_FireBird_Database_Transaction_prepare_2pc, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Statement_methods[] = {
	ZEND_ME(FireBird_Statement, __construct, arginfo_class_FireBird_Statement___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FireBird_Statement, fetch_object, arginfo_class_FireBird_Statement_fetch_object, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, fetch_array, arginfo_class_FireBird_Statement_fetch_array, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, fetch_row, arginfo_class_FireBird_Statement_fetch_row, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, set_fetch_flags, arginfo_class_FireBird_Statement_set_fetch_flags, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, execute, arginfo_class_FireBird_Statement_execute, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, close_cursor, arginfo_class_FireBird_Statement_close_cursor, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, free, arginfo_class_FireBird_Statement_free, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, get_var_info_in, arginfo_class_FireBird_Statement_get_var_info_in, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, get_var_info_out, arginfo_class_FireBird_Statement_get_var_info_out, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, get_statistics, arginfo_class_FireBird_Statement_get_statistics, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, get_plan, arginfo_class_FireBird_Statement_get_plan, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, set_timeout, arginfo_class_FireBird_Statement_set_timeout, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, get_timeout, arginfo_class_FireBird_Statement_get_timeout, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, create_batch, arginfo_class_FireBird_Statement_create_batch, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Statement, set_name, arginfo_class_FireBird_Statement_set_name, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Batch_methods[] = {
	ZEND_ME(FireBird_Batch, __construct, arginfo_class_FireBird_Batch___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FireBird_Batch, add, arginfo_class_FireBird_Batch_add, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Batch, add_array, arginfo_class_FireBird_Batch_add_array, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Batch, execute, arginfo_class_FireBird_Batch_execute, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Batch, cancel, arginfo_class_FireBird_Batch_cancel, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Batch, free, arginfo_class_FireBird_Batch_free, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Scrollable_methods[] = {
	ZEND_ME(FireBird_Scrollable, __construct, arginfo_class_FireBird_Scrollable___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FireBird_Scrollable, execute, arginfo_class_FireBird_Scrollable_execute, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Scrollable, set_fetch_flags, arginfo_class_FireBird_Scrollable_set_fetch_flags, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Scrollable, fetch_next, arginfo_class_FireBird_Scrollable_fetch_next, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Scrollable, fetch_prior, arginfo_class_FireBird_Scrollable_fetch_prior, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Scrollable, fetch_first, arginfo_class_FireBird_Scrollable_fetch_first, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Scrollable, fetch_last, arginfo_class_FireBird_Scrollable_fetch_last, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Scrollable, fetch_absolute, arginfo_class_FireBird_Scrollable_fetch_absolute, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Scrollable, fetch_relative, arginfo_class_FireBird_Scrollable_fetch_relative, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Scrollable, is_bof, arginfo_class_FireBird_Scrollable_is_bof, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Scrollable, is_eof, arginfo_class_FireBird_Scrollable_is_eof, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Scrollable, count, arginfo_class_FireBird_Scrollable_count, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Scrollable, close, arginfo_class_FireBird_Scrollable_close, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Blob_methods[] = {
	ZEND_ME(FireBird_Blob, __construct, arginfo_class_FireBird_Blob___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Blob, id, arginfo_class_FireBird_Blob_id, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Blob, create, arginfo_class_FireBird_Blob_create, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Blob, open, arginfo_class_FireBird_Blob_open, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Blob, close, arginfo_class_FireBird_Blob_close, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Blob, cancel, arginfo_class_FireBird_Blob_cancel, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Blob, get, arginfo_class_FireBird_Blob_get, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Blob, put, arginfo_class_FireBird_Blob_put, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Blob, seek, arginfo_class_FireBird_Blob_seek, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Event_methods[] = {
	ZEND_ME(FireBird_Event, __construct, arginfo_class_FireBird_Event___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FireBird_Event, cancel, arginfo_class_FireBird_Event_cancel, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Service_methods[] = {
	ZEND_ME(FireBird_Service, __construct, arginfo_class_FireBird_Service___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FireBird_Service, connect, arginfo_class_FireBird_Service_connect, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(FireBird_Service, disconnect, arginfo_class_FireBird_Service_disconnect, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, get_server_info, arginfo_class_FireBird_Service_get_server_info, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, get_db_info, arginfo_class_FireBird_Service_get_db_info, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, backup, arginfo_class_FireBird_Service_backup, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, restore, arginfo_class_FireBird_Service_restore, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, backup_on_server, arginfo_class_FireBird_Service_backup_on_server, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, restore_on_server, arginfo_class_FireBird_Service_restore_on_server, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, shutdown, arginfo_class_FireBird_Service_shutdown, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, online, arginfo_class_FireBird_Service_online, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, set_page_buffers, arginfo_class_FireBird_Service_set_page_buffers, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, set_sweep_interval, arginfo_class_FireBird_Service_set_sweep_interval, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, set_write_mode, arginfo_class_FireBird_Service_set_write_mode, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, set_access_mode, arginfo_class_FireBird_Service_set_access_mode, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, sweep, arginfo_class_FireBird_Service_sweep, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, get_server_log, arginfo_class_FireBird_Service_get_server_log, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Service, get_server_log_lines, arginfo_class_FireBird_Service_get_server_log_lines, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Transaction_Builder_methods[] = {
	ZEND_ME(FireBird_Transaction_Builder, __construct, arginfo_class_FireBird_Transaction_Builder___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, read_only, arginfo_class_FireBird_Transaction_Builder_read_only, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, ignore_limbo, arginfo_class_FireBird_Transaction_Builder_ignore_limbo, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, auto_commit, arginfo_class_FireBird_Transaction_Builder_auto_commit, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, no_auto_undo, arginfo_class_FireBird_Transaction_Builder_no_auto_undo, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, wait, arginfo_class_FireBird_Transaction_Builder_wait, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, reserving_table, arginfo_class_FireBird_Transaction_Builder_reserving_table, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, isolation_snapshot, arginfo_class_FireBird_Transaction_Builder_isolation_snapshot, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, isolation_snapshot_table_stability, arginfo_class_FireBird_Transaction_Builder_isolation_snapshot_table_stability, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, isolation_read_committed_record_version, arginfo_class_FireBird_Transaction_Builder_isolation_read_committed_record_version, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, isolation_read_committed_no_record_version, arginfo_class_FireBird_Transaction_Builder_isolation_read_committed_no_record_version, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, isolation_read_committed_read_consistency, arginfo_class_FireBird_Transaction_Builder_isolation_read_committed_read_consistency, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Transaction_Builder, dump_state, arginfo_class_FireBird_Transaction_Builder_dump_state, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_FireBird_Blob_Id_methods[] = {
	ZEND_ME(FireBird_Blob_Id, __construct, arginfo_class_FireBird_Blob_Id___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FireBird_Blob_Id, __toString, arginfo_class_FireBird_Blob_Id___toString, ZEND_ACC_PUBLIC)
	ZEND_ME(FireBird_Blob_Id, from_str, arginfo_class_FireBird_Blob_Id_from_str, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static void register_firebird_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("FireBird\\FETCH_BLOB_TEXT", FBP_FETCH_BLOB_TEXT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("FireBird\\FETCH_DATETIME_TICKS", FBP_FETCH_DATETIME_TICKS, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("FireBird\\TICKS_PER_SECOND", FBP_TICKS_PER_SECOND, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("FireBird\\TICKS_PER_DAY", FBP_TICKS_PER_DAY, CONST_PERSISTENT);
}

static zend_class_entry *register_class_FireBird_Blob_Type(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("FireBird\\Blob_Type", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Segmented", NULL);

	zend_enum_add_case_cstr(class_entry, "Streamed", NULL);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Blob_Seek(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("FireBird\\Blob_Seek", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Start", NULL);

	zend_enum_add_case_cstr(class_entry, "Current", NULL);

	zend_enum_add_case_cstr(class_entry, "End", NULL);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Shutdown_Mode(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("FireBird\\Shutdown_Mode", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Multi", NULL);

	zend_enum_add_case_cstr(class_entry, "Single", NULL);

	zend_enum_add_case_cstr(class_entry, "Full", NULL);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Shutdown_Method(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("FireBird\\Shutdown_Method", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Force", NULL);

	zend_enum_add_case_cstr(class_entry, "Attachments", NULL);

	zend_enum_add_case_cstr(class_entry, "Transactions", NULL);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Online_Mode(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("FireBird\\Online_Mode", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Normal", NULL);

	zend_enum_add_case_cstr(class_entry, "Multi", NULL);

	zend_enum_add_case_cstr(class_entry, "Single", NULL);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Write_Mode(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("FireBird\\Write_Mode", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Sync", NULL);

	zend_enum_add_case_cstr(class_entry, "Async", NULL);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Access_Mode(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("FireBird\\Access_Mode", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "ReadWrite", NULL);

	zend_enum_add_case_cstr(class_entry, "ReadOnly", NULL);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Transaction(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Transaction", class_FireBird_Transaction_methods);
	class_entry = zend_register_internal_interface(&ce);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Database(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Database", class_FireBird_Database_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval property_args_default_value;
	ZVAL_UNDEF(&property_args_default_value);
	zend_string *property_args_class_FireBird_Connect_Args = zend_string_init("FireBird\\Connect_Args", sizeof("FireBird\\Connect_Args") - 1, 1);
	zend_string *property_args_class_FireBird_Create_Args = zend_string_init("FireBird\\Create_Args", sizeof("FireBird\\Create_Args") - 1, 1);
	zend_type_list *property_args_type_list = (zend_type_list *)malloc(ZEND_TYPE_LIST_SIZE(2));
	property_args_type_list->num_types = 2;
	property_args_type_list->types[0] = (zend_type) ZEND_TYPE_INIT_CLASS(property_args_class_FireBird_Connect_Args, 0, 0);
	property_args_type_list->types[1] = (zend_type) ZEND_TYPE_INIT_CLASS(property_args_class_FireBird_Create_Args, 0, 0);
	zend_type property_args_type = ZEND_TYPE_INIT_UNION(property_args_type_list, MAY_BE_NULL);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_ARGS), &property_args_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, property_args_type);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Dtc(zend_class_entry *class_entry_FireBird_Transaction)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Dtc", class_FireBird_Dtc_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);
	zend_class_implements(class_entry, 1, class_entry_FireBird_Transaction);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Queryable(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Queryable", class_FireBird_Queryable_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_ABSTRACT);

	zval property_database_default_value;
	ZVAL_UNDEF(&property_database_default_value);
	zend_string *property_database_name = zend_string_init("database", sizeof("database") - 1, true);
	zend_string *property_database_class_FireBird_Database = zend_string_init("FireBird\\Database", sizeof("FireBird\\Database")-1, 1);
	zend_declare_typed_property(class_entry, property_database_name, &property_database_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_database_class_FireBird_Database, 0, 0));
	zend_string_release_ex(property_database_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Distributed_Transaction(zend_class_entry *class_entry_FireBird_Queryable)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Distributed_Transaction", class_FireBird_Distributed_Transaction_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_FireBird_Queryable, 0);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Database_Transaction(zend_class_entry *class_entry_FireBird_Queryable, zend_class_entry *class_entry_FireBird_Transaction)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Database_Transaction", class_FireBird_Database_Transaction_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_FireBird_Queryable, 0);
	zend_class_implements(class_entry, 1, class_entry_FireBird_Transaction);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Statement(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Statement", class_FireBird_Statement_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval property_name_default_value;
	ZVAL_UNDEF(&property_name_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_NAME), &property_name_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	zval property_in_vars_count_default_value;
	ZVAL_UNDEF(&property_in_vars_count_default_value);
	zend_string *property_in_vars_count_name = zend_string_init("in_vars_count", sizeof("in_vars_count") - 1, true);
	zend_declare_typed_property(class_entry, property_in_vars_count_name, &property_in_vars_count_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_in_vars_count_name, true);

	zval property_out_vars_count_default_value;
	ZVAL_UNDEF(&property_out_vars_count_default_value);
	zend_string *property_out_vars_count_name = zend_string_init("out_vars_count", sizeof("out_vars_count") - 1, true);
	zend_declare_typed_property(class_entry, property_out_vars_count_name, &property_out_vars_count_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_out_vars_count_name, true);

	zval property_database_default_value;
	ZVAL_UNDEF(&property_database_default_value);
	zend_string *property_database_name = zend_string_init("database", sizeof("database") - 1, true);
	zend_string *property_database_class_FireBird_Database = zend_string_init("FireBird\\Database", sizeof("FireBird\\Database")-1, 1);
	zend_declare_typed_property(class_entry, property_database_name, &property_database_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_database_class_FireBird_Database, 0, 0));
	zend_string_release_ex(property_database_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Batch(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Batch", class_FireBird_Batch_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval property_statement_default_value;
	ZVAL_UNDEF(&property_statement_default_value);
	zend_string *property_statement_name = zend_string_init("statement", sizeof("statement") - 1, true);
	zend_string *property_statement_class_FireBird_Statement = zend_string_init("FireBird\\Statement", sizeof("FireBird\\Statement")-1, 1);
	zend_declare_typed_property(class_entry, property_statement_name, &property_statement_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_statement_class_FireBird_Statement, 0, 0));
	zend_string_release_ex(property_statement_name, true);

	zval property_pending_bytes_default_value;
	ZVAL_UNDEF(&property_pending_bytes_default_value);
	zend_string *property_pending_bytes_name = zend_string_init("pending_bytes", sizeof("pending_bytes") - 1, true);
	zend_declare_typed_property(class_entry, property_pending_bytes_name, &property_pending_bytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_pending_bytes_name, true);

	zval property_total_bytes_default_value;
	ZVAL_UNDEF(&property_total_bytes_default_value);
	zend_string *property_total_bytes_name = zend_string_init("total_bytes", sizeof("total_bytes") - 1, true);
	zend_declare_typed_property(class_entry, property_total_bytes_name, &property_total_bytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_total_bytes_name, true);

	zval property_blob_count_default_value;
	ZVAL_UNDEF(&property_blob_count_default_value);
	zend_string *property_blob_count_name = zend_string_init("blob_count", sizeof("blob_count") - 1, true);
	zend_declare_typed_property(class_entry, property_blob_count_name, &property_blob_count_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_blob_count_name, true);

	zval property_blob_bytes_default_value;
	ZVAL_UNDEF(&property_blob_bytes_default_value);
	zend_string *property_blob_bytes_name = zend_string_init("blob_bytes", sizeof("blob_bytes") - 1, true);
	zend_declare_typed_property(class_entry, property_blob_bytes_name, &property_blob_bytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_blob_bytes_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Scrollable(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Scrollable", class_FireBird_Scrollable_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval property_database_default_value;
	ZVAL_UNDEF(&property_database_default_value);
	zend_string *property_database_name = zend_string_init("database", sizeof("database") - 1, true);
	zend_string *property_database_class_FireBird_Database = zend_string_init("FireBird\\Database", sizeof("FireBird\\Database")-1, 1);
	zend_declare_typed_property(class_entry, property_database_name, &property_database_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_database_class_FireBird_Database, 0, 0));
	zend_string_release_ex(property_database_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Blob(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Blob", class_FireBird_Blob_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval property_num_segments_default_value;
	ZVAL_UNDEF(&property_num_segments_default_value);
	zend_string *property_num_segments_name = zend_string_init("num_segments", sizeof("num_segments") - 1, true);
	zend_declare_typed_property(class_entry, property_num_segments_name, &property_num_segments_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_num_segments_name, true);

	zval property_max_segment_default_value;
	ZVAL_UNDEF(&property_max_segment_default_value);
	zend_string *property_max_segment_name = zend_string_init("max_segment", sizeof("max_segment") - 1, true);
	zend_declare_typed_property(class_entry, property_max_segment_name, &property_max_segment_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_max_segment_name, true);

	zval property_total_length_default_value;
	ZVAL_UNDEF(&property_total_length_default_value);
	zend_string *property_total_length_name = zend_string_init("total_length", sizeof("total_length") - 1, true);
	zend_declare_typed_property(class_entry, property_total_length_name, &property_total_length_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_total_length_name, true);

	zval property_type_default_value;
	ZVAL_UNDEF(&property_type_default_value);
	zend_string *property_type_class_FireBird_Blob_Type = zend_string_init("FireBird\\Blob_Type", sizeof("FireBird\\Blob_Type")-1, 1);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_TYPE), &property_type_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_type_class_FireBird_Blob_Type, 0, 0));

	zval property_position_default_value;
	ZVAL_UNDEF(&property_position_default_value);
	zend_string *property_position_name = zend_string_init("position", sizeof("position") - 1, true);
	zend_declare_typed_property(class_entry, property_position_name, &property_position_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_position_name, true);

	zval property_is_writable_default_value;
	ZVAL_UNDEF(&property_is_writable_default_value);
	zend_string *property_is_writable_name = zend_string_init("is_writable", sizeof("is_writable") - 1, true);
	zend_declare_typed_property(class_entry, property_is_writable_name, &property_is_writable_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_is_writable_name, true);

	zval property_transaction_default_value;
	ZVAL_UNDEF(&property_transaction_default_value);
	zend_string *property_transaction_name = zend_string_init("transaction", sizeof("transaction") - 1, true);
	zend_string *property_transaction_class_FireBird_Queryable = zend_string_init("FireBird\\Queryable", sizeof("FireBird\\Queryable")-1, 1);
	zend_declare_typed_property(class_entry, property_transaction_name, &property_transaction_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_transaction_class_FireBird_Queryable, 0, 0));
	zend_string_release_ex(property_transaction_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Event(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Event", class_FireBird_Event_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_database_default_value;
	ZVAL_UNDEF(&property_database_default_value);
	zend_string *property_database_name = zend_string_init("database", sizeof("database") - 1, true);
	zend_string *property_database_class_FireBird_Database = zend_string_init("FireBird\\Database", sizeof("FireBird\\Database")-1, 1);
	zend_declare_typed_property(class_entry, property_database_name, &property_database_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_database_class_FireBird_Database, 0, 0));
	zend_string_release_ex(property_database_name, true);

	zval property_name_default_value;
	ZVAL_UNDEF(&property_name_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_NAME), &property_name_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Service(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Service", class_FireBird_Service_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval const_BKP_IGNORE_CHECKSUMS_value;
	ZVAL_LONG(&const_BKP_IGNORE_CHECKSUMS_value, isc_spb_bkp_ignore_checksums);
	zend_string *const_BKP_IGNORE_CHECKSUMS_name = zend_string_init_interned("BKP_IGNORE_CHECKSUMS", sizeof("BKP_IGNORE_CHECKSUMS") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_BKP_IGNORE_CHECKSUMS_name, &const_BKP_IGNORE_CHECKSUMS_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_BKP_IGNORE_CHECKSUMS_name, true);

	zval const_BKP_IGNORE_LIMBO_value;
	ZVAL_LONG(&const_BKP_IGNORE_LIMBO_value, isc_spb_bkp_ignore_limbo);
	zend_string *const_BKP_IGNORE_LIMBO_name = zend_string_init_interned("BKP_IGNORE_LIMBO", sizeof("BKP_IGNORE_LIMBO") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_BKP_IGNORE_LIMBO_name, &const_BKP_IGNORE_LIMBO_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_BKP_IGNORE_LIMBO_name, true);

	zval const_BKP_METADATA_ONLY_value;
	ZVAL_LONG(&const_BKP_METADATA_ONLY_value, isc_spb_bkp_metadata_only);
	zend_string *const_BKP_METADATA_ONLY_name = zend_string_init_interned("BKP_METADATA_ONLY", sizeof("BKP_METADATA_ONLY") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_BKP_METADATA_ONLY_name, &const_BKP_METADATA_ONLY_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_BKP_METADATA_ONLY_name, true);

	zval const_BKP_NO_GARBAGE_COLLECT_value;
	ZVAL_LONG(&const_BKP_NO_GARBAGE_COLLECT_value, isc_spb_bkp_no_garbage_collect);
	zend_string *const_BKP_NO_GARBAGE_COLLECT_name = zend_string_init_interned("BKP_NO_GARBAGE_COLLECT", sizeof("BKP_NO_GARBAGE_COLLECT") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_BKP_NO_GARBAGE_COLLECT_name, &const_BKP_NO_GARBAGE_COLLECT_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_BKP_NO_GARBAGE_COLLECT_name, true);

	zval const_BKP_NON_TRANSPORTABLE_value;
	ZVAL_LONG(&const_BKP_NON_TRANSPORTABLE_value, isc_spb_bkp_non_transportable);
	zend_string *const_BKP_NON_TRANSPORTABLE_name = zend_string_init_interned("BKP_NON_TRANSPORTABLE", sizeof("BKP_NON_TRANSPORTABLE") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_BKP_NON_TRANSPORTABLE_name, &const_BKP_NON_TRANSPORTABLE_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_BKP_NON_TRANSPORTABLE_name, true);

	zval const_BKP_CONVERT_value;
	ZVAL_LONG(&const_BKP_CONVERT_value, isc_spb_bkp_convert);
	zend_string *const_BKP_CONVERT_name = zend_string_init_interned("BKP_CONVERT", sizeof("BKP_CONVERT") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_BKP_CONVERT_name, &const_BKP_CONVERT_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_BKP_CONVERT_name, true);

	zval const_BKP_EXPAND_value;
	ZVAL_LONG(&const_BKP_EXPAND_value, isc_spb_bkp_expand);
	zend_string *const_BKP_EXPAND_name = zend_string_init_interned("BKP_EXPAND", sizeof("BKP_EXPAND") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_BKP_EXPAND_name, &const_BKP_EXPAND_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_BKP_EXPAND_name, true);

	zval const_BKP_NO_TRIGGERS_value;
	ZVAL_LONG(&const_BKP_NO_TRIGGERS_value, isc_spb_bkp_no_triggers);
	zend_string *const_BKP_NO_TRIGGERS_name = zend_string_init_interned("BKP_NO_TRIGGERS", sizeof("BKP_NO_TRIGGERS") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_BKP_NO_TRIGGERS_name, &const_BKP_NO_TRIGGERS_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_BKP_NO_TRIGGERS_name, true);

	zval const_BKP_ZIP_value;
	ZVAL_LONG(&const_BKP_ZIP_value, isc_spb_bkp_zip);
	zend_string *const_BKP_ZIP_name = zend_string_init_interned("BKP_ZIP", sizeof("BKP_ZIP") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_BKP_ZIP_name, &const_BKP_ZIP_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_BKP_ZIP_name, true);

	zval const_BKP_DIRECT_IO_value;
	ZVAL_LONG(&const_BKP_DIRECT_IO_value, isc_spb_bkp_direct_io);
	zend_string *const_BKP_DIRECT_IO_name = zend_string_init_interned("BKP_DIRECT_IO", sizeof("BKP_DIRECT_IO") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_BKP_DIRECT_IO_name, &const_BKP_DIRECT_IO_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_BKP_DIRECT_IO_name, true);

	zval const_RES_CREATE_value;
	ZVAL_LONG(&const_RES_CREATE_value, isc_spb_res_create);
	zend_string *const_RES_CREATE_name = zend_string_init_interned("RES_CREATE", sizeof("RES_CREATE") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_RES_CREATE_name, &const_RES_CREATE_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_RES_CREATE_name, true);

	zval const_RES_REPLACE_value;
	ZVAL_LONG(&const_RES_REPLACE_value, isc_spb_res_replace);
	zend_string *const_RES_REPLACE_name = zend_string_init_interned("RES_REPLACE", sizeof("RES_REPLACE") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_RES_REPLACE_name, &const_RES_REPLACE_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_RES_REPLACE_name, true);

	zval const_RES_DEACTIVATE_IDX_value;
	ZVAL_LONG(&const_RES_DEACTIVATE_IDX_value, isc_spb_res_deactivate_idx);
	zend_string *const_RES_DEACTIVATE_IDX_name = zend_string_init_interned("RES_DEACTIVATE_IDX", sizeof("RES_DEACTIVATE_IDX") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_RES_DEACTIVATE_IDX_name, &const_RES_DEACTIVATE_IDX_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_RES_DEACTIVATE_IDX_name, true);

	zval const_RES_NO_SHADOW_value;
	ZVAL_LONG(&const_RES_NO_SHADOW_value, isc_spb_res_no_shadow);
	zend_string *const_RES_NO_SHADOW_name = zend_string_init_interned("RES_NO_SHADOW", sizeof("RES_NO_SHADOW") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_RES_NO_SHADOW_name, &const_RES_NO_SHADOW_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_RES_NO_SHADOW_name, true);

	zval const_RES_NO_VALIDITY_value;
	ZVAL_LONG(&const_RES_NO_VALIDITY_value, isc_spb_res_no_validity);
	zend_string *const_RES_NO_VALIDITY_name = zend_string_init_interned("RES_NO_VALIDITY", sizeof("RES_NO_VALIDITY") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_RES_NO_VALIDITY_name, &const_RES_NO_VALIDITY_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_RES_NO_VALIDITY_name, true);

	zval const_RES_ONE_AT_A_TIME_value;
	ZVAL_LONG(&const_RES_ONE_AT_A_TIME_value, isc_spb_res_one_at_a_time);
	zend_string *const_RES_ONE_AT_A_TIME_name = zend_string_init_interned("RES_ONE_AT_A_TIME", sizeof("RES_ONE_AT_A_TIME") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_RES_ONE_AT_A_TIME_name, &const_RES_ONE_AT_A_TIME_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_RES_ONE_AT_A_TIME_name, true);

	zval const_RES_USE_ALL_SPACE_value;
	ZVAL_LONG(&const_RES_USE_ALL_SPACE_value, isc_spb_res_use_all_space);
	zend_string *const_RES_USE_ALL_SPACE_name = zend_string_init_interned("RES_USE_ALL_SPACE", sizeof("RES_USE_ALL_SPACE") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_RES_USE_ALL_SPACE_name, &const_RES_USE_ALL_SPACE_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_RES_USE_ALL_SPACE_name, true);

	zval const_RES_METADATA_ONLY_value;
	ZVAL_LONG(&const_RES_METADATA_ONLY_value, isc_spb_res_metadata_only);
	zend_string *const_RES_METADATA_ONLY_name = zend_string_init_interned("RES_METADATA_ONLY", sizeof("RES_METADATA_ONLY") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_RES_METADATA_ONLY_name, &const_RES_METADATA_ONLY_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_RES_METADATA_ONLY_name, true);

	zval const_RES_DIRECT_IO_value;
	ZVAL_LONG(&const_RES_DIRECT_IO_value, isc_spb_res_direct_io);
	zend_string *const_RES_DIRECT_IO_name = zend_string_init_interned("RES_DIRECT_IO", sizeof("RES_DIRECT_IO") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_RES_DIRECT_IO_name, &const_RES_DIRECT_IO_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_RES_DIRECT_IO_name, true);

	zval property_args_default_value;
	ZVAL_UNDEF(&property_args_default_value);
	zend_string *property_args_class_FireBird_Service_Connect_Args = zend_string_init("FireBird\\Service_Connect_Args", sizeof("FireBird\\Service_Connect_Args")-1, 1);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_ARGS), &property_args_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_args_class_FireBird_Service_Connect_Args, 0, 0));

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Transaction_Builder(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Transaction_Builder", class_FireBird_Transaction_Builder_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval const_SHARED_READ_value;
	ZVAL_LONG(&const_SHARED_READ_value, FBP_RESERVE_SHARED_READ);
	zend_string *const_SHARED_READ_name = zend_string_init_interned("SHARED_READ", sizeof("SHARED_READ") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_SHARED_READ_name, &const_SHARED_READ_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_SHARED_READ_name, true);

	zval const_PROTECTED_READ_value;
	ZVAL_LONG(&const_PROTECTED_READ_value, FBP_RESERVE_PROTECTED_READ);
	zend_string *const_PROTECTED_READ_name = zend_string_init_interned("PROTECTED_READ", sizeof("PROTECTED_READ") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_PROTECTED_READ_name, &const_PROTECTED_READ_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_PROTECTED_READ_name, true);

	zval const_SHARED_WRITE_value;
	ZVAL_LONG(&const_SHARED_WRITE_value, FBP_RESERVE_SHARED_WRITE);
	zend_string *const_SHARED_WRITE_name = zend_string_init_interned("SHARED_WRITE", sizeof("SHARED_WRITE") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_SHARED_WRITE_name, &const_SHARED_WRITE_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_SHARED_WRITE_name, true);

	zval const_PROTECTED_WRITE_value;
	ZVAL_LONG(&const_PROTECTED_WRITE_value, FBP_RESERVE_PROTECTED_WRITE);
	zend_string *const_PROTECTED_WRITE_name = zend_string_init_interned("PROTECTED_WRITE", sizeof("PROTECTED_WRITE") - 1, true);
	zend_declare_typed_class_constant(class_entry, const_PROTECTED_WRITE_name, &const_PROTECTED_WRITE_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(const_PROTECTED_WRITE_name, true);

	zval property_is_read_only_default_value;
	ZVAL_UNDEF(&property_is_read_only_default_value);
	zend_string *property_is_read_only_name = zend_string_init("is_read_only", sizeof("is_read_only") - 1, true);
	zend_declare_typed_property(class_entry, property_is_read_only_name, &property_is_read_only_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_is_read_only_name, true);

	zval property_is_ignore_limbo_default_value;
	ZVAL_UNDEF(&property_is_ignore_limbo_default_value);
	zend_string *property_is_ignore_limbo_name = zend_string_init("is_ignore_limbo", sizeof("is_ignore_limbo") - 1, true);
	zend_declare_typed_property(class_entry, property_is_ignore_limbo_name, &property_is_ignore_limbo_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_is_ignore_limbo_name, true);

	zval property_is_auto_commit_default_value;
	ZVAL_UNDEF(&property_is_auto_commit_default_value);
	zend_string *property_is_auto_commit_name = zend_string_init("is_auto_commit", sizeof("is_auto_commit") - 1, true);
	zend_declare_typed_property(class_entry, property_is_auto_commit_name, &property_is_auto_commit_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_is_auto_commit_name, true);

	zval property_is_no_auto_undo_default_value;
	ZVAL_UNDEF(&property_is_no_auto_undo_default_value);
	zend_string *property_is_no_auto_undo_name = zend_string_init("is_no_auto_undo", sizeof("is_no_auto_undo") - 1, true);
	zend_declare_typed_property(class_entry, property_is_no_auto_undo_name, &property_is_no_auto_undo_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_is_no_auto_undo_name, true);

	zval property_isolation_mode_default_value;
	ZVAL_UNDEF(&property_isolation_mode_default_value);
	zend_string *property_isolation_mode_name = zend_string_init("isolation_mode", sizeof("isolation_mode") - 1, true);
	zend_declare_typed_property(class_entry, property_isolation_mode_name, &property_isolation_mode_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_isolation_mode_name, true);

	zval property_lock_timeout_default_value;
	ZVAL_UNDEF(&property_lock_timeout_default_value);
	zend_string *property_lock_timeout_name = zend_string_init("lock_timeout", sizeof("lock_timeout") - 1, true);
	zend_declare_typed_property(class_entry, property_lock_timeout_name, &property_lock_timeout_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_lock_timeout_name, true);

	zval property_snapshot_at_number_default_value;
	ZVAL_UNDEF(&property_snapshot_at_number_default_value);
	zend_string *property_snapshot_at_number_name = zend_string_init("snapshot_at_number", sizeof("snapshot_at_number") - 1, true);
	zend_declare_typed_property(class_entry, property_snapshot_at_number_name, &property_snapshot_at_number_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY|ZEND_ACC_VIRTUAL, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_snapshot_at_number_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Server_Info(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Server_Info", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval property_server_version_default_value;
	ZVAL_UNDEF(&property_server_version_default_value);
	zend_string *property_server_version_name = zend_string_init("server_version", sizeof("server_version") - 1, true);
	zend_declare_typed_property(class_entry, property_server_version_name, &property_server_version_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_server_version_name, true);

	zval property_implementation_default_value;
	ZVAL_UNDEF(&property_implementation_default_value);
	zend_string *property_implementation_name = zend_string_init("implementation", sizeof("implementation") - 1, true);
	zend_declare_typed_property(class_entry, property_implementation_name, &property_implementation_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_implementation_name, true);

	zval property_get_env_default_value;
	ZVAL_UNDEF(&property_get_env_default_value);
	zend_string *property_get_env_name = zend_string_init("get_env", sizeof("get_env") - 1, true);
	zend_declare_typed_property(class_entry, property_get_env_name, &property_get_env_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_get_env_name, true);

	zval property_get_env_lock_default_value;
	ZVAL_UNDEF(&property_get_env_lock_default_value);
	zend_string *property_get_env_lock_name = zend_string_init("get_env_lock", sizeof("get_env_lock") - 1, true);
	zend_declare_typed_property(class_entry, property_get_env_lock_name, &property_get_env_lock_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_get_env_lock_name, true);

	zval property_get_env_msg_default_value;
	ZVAL_UNDEF(&property_get_env_msg_default_value);
	zend_string *property_get_env_msg_name = zend_string_init("get_env_msg", sizeof("get_env_msg") - 1, true);
	zend_declare_typed_property(class_entry, property_get_env_msg_name, &property_get_env_msg_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_get_env_msg_name, true);

	zval property_user_dbpath_default_value;
	ZVAL_UNDEF(&property_user_dbpath_default_value);
	zend_string *property_user_dbpath_name = zend_string_init("user_dbpath", sizeof("user_dbpath") - 1, true);
	zend_declare_typed_property(class_entry, property_user_dbpath_name, &property_user_dbpath_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_user_dbpath_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Server_Db_Info(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Server_Db_Info", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval property_num_att_default_value;
	ZVAL_UNDEF(&property_num_att_default_value);
	zend_string *property_num_att_name = zend_string_init("num_att", sizeof("num_att") - 1, true);
	zend_declare_typed_property(class_entry, property_num_att_name, &property_num_att_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_num_att_name, true);

	zval property_num_db_default_value;
	ZVAL_UNDEF(&property_num_db_default_value);
	zend_string *property_num_db_name = zend_string_init("num_db", sizeof("num_db") - 1, true);
	zend_declare_typed_property(class_entry, property_num_db_name, &property_num_db_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_num_db_name, true);

	zval property_databases_default_value;
	ZVAL_UNDEF(&property_databases_default_value);
	zend_string *property_databases_name = zend_string_init("databases", sizeof("databases") - 1, true);
	zend_declare_typed_property(class_entry, property_databases_name, &property_databases_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_databases_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Fb_Status_Item(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Fb_Status_Item", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_code_default_value;
	ZVAL_UNDEF(&property_code_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_CODE), &property_code_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));

	zval property_message_default_value;
	ZVAL_UNDEF(&property_message_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_MESSAGE), &property_message_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Transaction_Info(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Transaction_Info", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval property_id_default_value;
	ZVAL_UNDEF(&property_id_default_value);
	zend_string *property_id_name = zend_string_init("id", sizeof("id") - 1, true);
	zend_declare_typed_property(class_entry, property_id_name, &property_id_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_id_name, true);

	zval property_oldest_interesting_default_value;
	ZVAL_UNDEF(&property_oldest_interesting_default_value);
	zend_string *property_oldest_interesting_name = zend_string_init("oldest_interesting", sizeof("oldest_interesting") - 1, true);
	zend_declare_typed_property(class_entry, property_oldest_interesting_name, &property_oldest_interesting_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_oldest_interesting_name, true);

	zval property_oldest_snapshot_default_value;
	ZVAL_UNDEF(&property_oldest_snapshot_default_value);
	zend_string *property_oldest_snapshot_name = zend_string_init("oldest_snapshot", sizeof("oldest_snapshot") - 1, true);
	zend_declare_typed_property(class_entry, property_oldest_snapshot_name, &property_oldest_snapshot_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_oldest_snapshot_name, true);

	zval property_oldest_active_default_value;
	ZVAL_UNDEF(&property_oldest_active_default_value);
	zend_string *property_oldest_active_name = zend_string_init("oldest_active", sizeof("oldest_active") - 1, true);
	zend_declare_typed_property(class_entry, property_oldest_active_name, &property_oldest_active_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_oldest_active_name, true);

	zval property_snapshot_number_default_value;
	ZVAL_UNDEF(&property_snapshot_number_default_value);
	zend_string *property_snapshot_number_name = zend_string_init("snapshot_number", sizeof("snapshot_number") - 1, true);
	zend_declare_typed_property(class_entry, property_snapshot_number_name, &property_snapshot_number_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_snapshot_number_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Db_Info(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Db_Info", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval property_reads_default_value;
	ZVAL_UNDEF(&property_reads_default_value);
	zend_string *property_reads_name = zend_string_init("reads", sizeof("reads") - 1, true);
	zend_declare_typed_property(class_entry, property_reads_name, &property_reads_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_reads_name, true);

	zval property_writes_default_value;
	ZVAL_UNDEF(&property_writes_default_value);
	zend_string *property_writes_name = zend_string_init("writes", sizeof("writes") - 1, true);
	zend_declare_typed_property(class_entry, property_writes_name, &property_writes_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_writes_name, true);

	zval property_fetches_default_value;
	ZVAL_UNDEF(&property_fetches_default_value);
	zend_string *property_fetches_name = zend_string_init("fetches", sizeof("fetches") - 1, true);
	zend_declare_typed_property(class_entry, property_fetches_name, &property_fetches_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_fetches_name, true);

	zval property_marks_default_value;
	ZVAL_UNDEF(&property_marks_default_value);
	zend_string *property_marks_name = zend_string_init("marks", sizeof("marks") - 1, true);
	zend_declare_typed_property(class_entry, property_marks_name, &property_marks_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_marks_name, true);

	zval property_page_size_default_value;
	ZVAL_UNDEF(&property_page_size_default_value);
	zend_string *property_page_size_name = zend_string_init("page_size", sizeof("page_size") - 1, true);
	zend_declare_typed_property(class_entry, property_page_size_name, &property_page_size_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_page_size_name, true);

	zval property_num_buffers_default_value;
	ZVAL_UNDEF(&property_num_buffers_default_value);
	zend_string *property_num_buffers_name = zend_string_init("num_buffers", sizeof("num_buffers") - 1, true);
	zend_declare_typed_property(class_entry, property_num_buffers_name, &property_num_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_num_buffers_name, true);

	zval property_current_memory_default_value;
	ZVAL_UNDEF(&property_current_memory_default_value);
	zend_string *property_current_memory_name = zend_string_init("current_memory", sizeof("current_memory") - 1, true);
	zend_declare_typed_property(class_entry, property_current_memory_name, &property_current_memory_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_current_memory_name, true);

	zval property_max_memory_default_value;
	ZVAL_UNDEF(&property_max_memory_default_value);
	zend_string *property_max_memory_name = zend_string_init("max_memory", sizeof("max_memory") - 1, true);
	zend_declare_typed_property(class_entry, property_max_memory_name, &property_max_memory_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_max_memory_name, true);

	zval property_allocation_default_value;
	ZVAL_UNDEF(&property_allocation_default_value);
	zend_string *property_allocation_name = zend_string_init("allocation", sizeof("allocation") - 1, true);
	zend_declare_typed_property(class_entry, property_allocation_name, &property_allocation_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_allocation_name, true);

	zval property_attachment_id_default_value;
	ZVAL_UNDEF(&property_attachment_id_default_value);
	zend_string *property_attachment_id_name = zend_string_init("attachment_id", sizeof("attachment_id") - 1, true);
	zend_declare_typed_property(class_entry, property_attachment_id_name, &property_attachment_id_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_attachment_id_name, true);

	zval property_isc_version_default_value;
	ZVAL_UNDEF(&property_isc_version_default_value);
	zend_string *property_isc_version_name = zend_string_init("isc_version", sizeof("isc_version") - 1, true);
	zend_declare_typed_property(class_entry, property_isc_version_name, &property_isc_version_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_isc_version_name, true);

	zval property_firebird_version_default_value;
	ZVAL_UNDEF(&property_firebird_version_default_value);
	zend_string *property_firebird_version_name = zend_string_init("firebird_version", sizeof("firebird_version") - 1, true);
	zend_declare_typed_property(class_entry, property_firebird_version_name, &property_firebird_version_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_firebird_version_name, true);

	zval property_sweep_interval_default_value;
	ZVAL_UNDEF(&property_sweep_interval_default_value);
	zend_string *property_sweep_interval_name = zend_string_init("sweep_interval", sizeof("sweep_interval") - 1, true);
	zend_declare_typed_property(class_entry, property_sweep_interval_name, &property_sweep_interval_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_sweep_interval_name, true);

	zval property_ods_version_default_value;
	ZVAL_UNDEF(&property_ods_version_default_value);
	zend_string *property_ods_version_name = zend_string_init("ods_version", sizeof("ods_version") - 1, true);
	zend_declare_typed_property(class_entry, property_ods_version_name, &property_ods_version_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_ods_version_name, true);

	zval property_ods_minor_version_default_value;
	ZVAL_UNDEF(&property_ods_minor_version_default_value);
	zend_string *property_ods_minor_version_name = zend_string_init("ods_minor_version", sizeof("ods_minor_version") - 1, true);
	zend_declare_typed_property(class_entry, property_ods_minor_version_name, &property_ods_minor_version_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_ods_minor_version_name, true);

	zval property_no_reserve_default_value;
	ZVAL_UNDEF(&property_no_reserve_default_value);
	zend_string *property_no_reserve_name = zend_string_init("no_reserve", sizeof("no_reserve") - 1, true);
	zend_declare_typed_property(class_entry, property_no_reserve_name, &property_no_reserve_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_no_reserve_name, true);

	zval property_forced_writes_default_value;
	ZVAL_UNDEF(&property_forced_writes_default_value);
	zend_string *property_forced_writes_name = zend_string_init("forced_writes", sizeof("forced_writes") - 1, true);
	zend_declare_typed_property(class_entry, property_forced_writes_name, &property_forced_writes_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_forced_writes_name, true);

	zval property_set_page_buffers_default_value;
	ZVAL_UNDEF(&property_set_page_buffers_default_value);
	zend_string *property_set_page_buffers_name = zend_string_init("set_page_buffers", sizeof("set_page_buffers") - 1, true);
	zend_declare_typed_property(class_entry, property_set_page_buffers_name, &property_set_page_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_set_page_buffers_name, true);

	zval property_db_sql_dialect_default_value;
	ZVAL_UNDEF(&property_db_sql_dialect_default_value);
	zend_string *property_db_sql_dialect_name = zend_string_init("db_sql_dialect", sizeof("db_sql_dialect") - 1, true);
	zend_declare_typed_property(class_entry, property_db_sql_dialect_name, &property_db_sql_dialect_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_db_sql_dialect_name, true);

	zval property_db_read_only_default_value;
	ZVAL_UNDEF(&property_db_read_only_default_value);
	zend_string *property_db_read_only_name = zend_string_init("db_read_only", sizeof("db_read_only") - 1, true);
	zend_declare_typed_property(class_entry, property_db_read_only_name, &property_db_read_only_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_db_read_only_name, true);

	zval property_db_size_in_pages_default_value;
	ZVAL_UNDEF(&property_db_size_in_pages_default_value);
	zend_string *property_db_size_in_pages_name = zend_string_init("db_size_in_pages", sizeof("db_size_in_pages") - 1, true);
	zend_declare_typed_property(class_entry, property_db_size_in_pages_name, &property_db_size_in_pages_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_db_size_in_pages_name, true);

	zval property_oldest_transaction_default_value;
	ZVAL_UNDEF(&property_oldest_transaction_default_value);
	zend_string *property_oldest_transaction_name = zend_string_init("oldest_transaction", sizeof("oldest_transaction") - 1, true);
	zend_declare_typed_property(class_entry, property_oldest_transaction_name, &property_oldest_transaction_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_oldest_transaction_name, true);

	zval property_oldest_active_default_value;
	ZVAL_UNDEF(&property_oldest_active_default_value);
	zend_string *property_oldest_active_name = zend_string_init("oldest_active", sizeof("oldest_active") - 1, true);
	zend_declare_typed_property(class_entry, property_oldest_active_name, &property_oldest_active_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_oldest_active_name, true);

	zval property_oldest_snapshot_default_value;
	ZVAL_UNDEF(&property_oldest_snapshot_default_value);
	zend_string *property_oldest_snapshot_name = zend_string_init("oldest_snapshot", sizeof("oldest_snapshot") - 1, true);
	zend_declare_typed_property(class_entry, property_oldest_snapshot_name, &property_oldest_snapshot_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_oldest_snapshot_name, true);

	zval property_next_transaction_default_value;
	ZVAL_UNDEF(&property_next_transaction_default_value);
	zend_string *property_next_transaction_name = zend_string_init("next_transaction", sizeof("next_transaction") - 1, true);
	zend_declare_typed_property(class_entry, property_next_transaction_name, &property_next_transaction_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_next_transaction_name, true);

	zval property_creation_date_default_value;
	ZVAL_UNDEF(&property_creation_date_default_value);
	zend_string *property_creation_date_name = zend_string_init("creation_date", sizeof("creation_date") - 1, true);
	zend_declare_typed_property(class_entry, property_creation_date_name, &property_creation_date_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_creation_date_name, true);

	zval property_db_file_size_default_value;
	ZVAL_UNDEF(&property_db_file_size_default_value);
	zend_string *property_db_file_size_name = zend_string_init("db_file_size", sizeof("db_file_size") - 1, true);
	zend_declare_typed_property(class_entry, property_db_file_size_name, &property_db_file_size_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_db_file_size_name, true);

	zval property_pages_used_default_value;
	ZVAL_UNDEF(&property_pages_used_default_value);
	zend_string *property_pages_used_name = zend_string_init("pages_used", sizeof("pages_used") - 1, true);
	zend_declare_typed_property(class_entry, property_pages_used_name, &property_pages_used_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_pages_used_name, true);

	zval property_pages_free_default_value;
	ZVAL_UNDEF(&property_pages_free_default_value);
	zend_string *property_pages_free_name = zend_string_init("pages_free", sizeof("pages_free") - 1, true);
	zend_declare_typed_property(class_entry, property_pages_free_name, &property_pages_free_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_pages_free_name, true);

	zval property_ses_idle_timeout_db_default_value;
	ZVAL_UNDEF(&property_ses_idle_timeout_db_default_value);
	zend_string *property_ses_idle_timeout_db_name = zend_string_init("ses_idle_timeout_db", sizeof("ses_idle_timeout_db") - 1, true);
	zend_declare_typed_property(class_entry, property_ses_idle_timeout_db_name, &property_ses_idle_timeout_db_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_ses_idle_timeout_db_name, true);

	zval property_ses_idle_timeout_att_default_value;
	ZVAL_UNDEF(&property_ses_idle_timeout_att_default_value);
	zend_string *property_ses_idle_timeout_att_name = zend_string_init("ses_idle_timeout_att", sizeof("ses_idle_timeout_att") - 1, true);
	zend_declare_typed_property(class_entry, property_ses_idle_timeout_att_name, &property_ses_idle_timeout_att_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_ses_idle_timeout_att_name, true);

	zval property_ses_idle_timeout_run_default_value;
	ZVAL_UNDEF(&property_ses_idle_timeout_run_default_value);
	zend_string *property_ses_idle_timeout_run_name = zend_string_init("ses_idle_timeout_run", sizeof("ses_idle_timeout_run") - 1, true);
	zend_declare_typed_property(class_entry, property_ses_idle_timeout_run_name, &property_ses_idle_timeout_run_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_ses_idle_timeout_run_name, true);

	zval property_conn_flags_default_value;
	ZVAL_UNDEF(&property_conn_flags_default_value);
	zend_string *property_conn_flags_name = zend_string_init("conn_flags", sizeof("conn_flags") - 1, true);
	zend_declare_typed_property(class_entry, property_conn_flags_name, &property_conn_flags_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_conn_flags_name, true);

	zval property_crypt_key_default_value;
	ZVAL_UNDEF(&property_crypt_key_default_value);
	zend_string *property_crypt_key_name = zend_string_init("crypt_key", sizeof("crypt_key") - 1, true);
	zend_declare_typed_property(class_entry, property_crypt_key_name, &property_crypt_key_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_crypt_key_name, true);

	zval property_crypt_state_default_value;
	ZVAL_UNDEF(&property_crypt_state_default_value);
	zend_string *property_crypt_state_name = zend_string_init("crypt_state", sizeof("crypt_state") - 1, true);
	zend_declare_typed_property(class_entry, property_crypt_state_name, &property_crypt_state_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_crypt_state_name, true);

	zval property_statement_timeout_db_default_value;
	ZVAL_UNDEF(&property_statement_timeout_db_default_value);
	zend_string *property_statement_timeout_db_name = zend_string_init("statement_timeout_db", sizeof("statement_timeout_db") - 1, true);
	zend_declare_typed_property(class_entry, property_statement_timeout_db_name, &property_statement_timeout_db_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_statement_timeout_db_name, true);

	zval property_statement_timeout_att_default_value;
	ZVAL_UNDEF(&property_statement_timeout_att_default_value);
	zend_string *property_statement_timeout_att_name = zend_string_init("statement_timeout_att", sizeof("statement_timeout_att") - 1, true);
	zend_declare_typed_property(class_entry, property_statement_timeout_att_name, &property_statement_timeout_att_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_statement_timeout_att_name, true);

	zval property_protocol_version_default_value;
	ZVAL_UNDEF(&property_protocol_version_default_value);
	zend_string *property_protocol_version_name = zend_string_init("protocol_version", sizeof("protocol_version") - 1, true);
	zend_declare_typed_property(class_entry, property_protocol_version_name, &property_protocol_version_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_protocol_version_name, true);

	zval property_crypt_plugin_default_value;
	ZVAL_UNDEF(&property_crypt_plugin_default_value);
	zend_string *property_crypt_plugin_name = zend_string_init("crypt_plugin", sizeof("crypt_plugin") - 1, true);
	zend_declare_typed_property(class_entry, property_crypt_plugin_name, &property_crypt_plugin_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_crypt_plugin_name, true);

	zval property_wire_crypt_default_value;
	ZVAL_UNDEF(&property_wire_crypt_default_value);
	zend_string *property_wire_crypt_name = zend_string_init("wire_crypt", sizeof("wire_crypt") - 1, true);
	zend_declare_typed_property(class_entry, property_wire_crypt_name, &property_wire_crypt_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_wire_crypt_name, true);

	zval property_next_attachment_default_value;
	ZVAL_UNDEF(&property_next_attachment_default_value);
	zend_string *property_next_attachment_name = zend_string_init("next_attachment", sizeof("next_attachment") - 1, true);
	zend_declare_typed_property(class_entry, property_next_attachment_name, &property_next_attachment_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_next_attachment_name, true);

	zval property_next_statement_default_value;
	ZVAL_UNDEF(&property_next_statement_default_value);
	zend_string *property_next_statement_name = zend_string_init("next_statement", sizeof("next_statement") - 1, true);
	zend_declare_typed_property(class_entry, property_next_statement_name, &property_next_statement_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_next_statement_name, true);

	zval property_db_guid_default_value;
	ZVAL_UNDEF(&property_db_guid_default_value);
	zend_string *property_db_guid_name = zend_string_init("db_guid", sizeof("db_guid") - 1, true);
	zend_declare_typed_property(class_entry, property_db_guid_name, &property_db_guid_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_db_guid_name, true);

	zval property_replica_mode_default_value;
	ZVAL_UNDEF(&property_replica_mode_default_value);
	zend_string *property_replica_mode_name = zend_string_init("replica_mode", sizeof("replica_mode") - 1, true);
	zend_declare_typed_property(class_entry, property_replica_mode_name, &property_replica_mode_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_replica_mode_name, true);

	zval property_username_default_value;
	ZVAL_UNDEF(&property_username_default_value);
	zend_string *property_username_name = zend_string_init("username", sizeof("username") - 1, true);
	zend_declare_typed_property(class_entry, property_username_name, &property_username_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_username_name, true);

	zval property_sqlrole_default_value;
	ZVAL_UNDEF(&property_sqlrole_default_value);
	zend_string *property_sqlrole_name = zend_string_init("sqlrole", sizeof("sqlrole") - 1, true);
	zend_declare_typed_property(class_entry, property_sqlrole_name, &property_sqlrole_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_sqlrole_name, true);

	zval property_parallel_workers_default_value;
	ZVAL_UNDEF(&property_parallel_workers_default_value);
	zend_string *property_parallel_workers_name = zend_string_init("parallel_workers", sizeof("parallel_workers") - 1, true);
	zend_declare_typed_property(class_entry, property_parallel_workers_name, &property_parallel_workers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_parallel_workers_name, true);

	zval property_wire_out_packets_default_value;
	ZVAL_UNDEF(&property_wire_out_packets_default_value);
	zend_string *property_wire_out_packets_name = zend_string_init("wire_out_packets", sizeof("wire_out_packets") - 1, true);
	zend_declare_typed_property(class_entry, property_wire_out_packets_name, &property_wire_out_packets_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_wire_out_packets_name, true);

	zval property_wire_in_packets_default_value;
	ZVAL_UNDEF(&property_wire_in_packets_default_value);
	zend_string *property_wire_in_packets_name = zend_string_init("wire_in_packets", sizeof("wire_in_packets") - 1, true);
	zend_declare_typed_property(class_entry, property_wire_in_packets_name, &property_wire_in_packets_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_wire_in_packets_name, true);

	zval property_wire_out_bytes_default_value;
	ZVAL_UNDEF(&property_wire_out_bytes_default_value);
	zend_string *property_wire_out_bytes_name = zend_string_init("wire_out_bytes", sizeof("wire_out_bytes") - 1, true);
	zend_declare_typed_property(class_entry, property_wire_out_bytes_name, &property_wire_out_bytes_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_wire_out_bytes_name, true);

	zval property_wire_in_bytes_default_value;
	ZVAL_UNDEF(&property_wire_in_bytes_default_value);
	zend_string *property_wire_in_bytes_name = zend_string_init("wire_in_bytes", sizeof("wire_in_bytes") - 1, true);
	zend_declare_typed_property(class_entry, property_wire_in_bytes_name, &property_wire_in_bytes_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_wire_in_bytes_name, true);

	zval property_wire_snd_packets_default_value;
	ZVAL_UNDEF(&property_wire_snd_packets_default_value);
	zend_string *property_wire_snd_packets_name = zend_string_init("wire_snd_packets", sizeof("wire_snd_packets") - 1, true);
	zend_declare_typed_property(class_entry, property_wire_snd_packets_name, &property_wire_snd_packets_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_wire_snd_packets_name, true);

	zval property_wire_rcv_packets_default_value;
	ZVAL_UNDEF(&property_wire_rcv_packets_default_value);
	zend_string *property_wire_rcv_packets_name = zend_string_init("wire_rcv_packets", sizeof("wire_rcv_packets") - 1, true);
	zend_declare_typed_property(class_entry, property_wire_rcv_packets_name, &property_wire_rcv_packets_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_wire_rcv_packets_name, true);

	zval property_wire_snd_bytes_default_value;
	ZVAL_UNDEF(&property_wire_snd_bytes_default_value);
	zend_string *property_wire_snd_bytes_name = zend_string_init("wire_snd_bytes", sizeof("wire_snd_bytes") - 1, true);
	zend_declare_typed_property(class_entry, property_wire_snd_bytes_name, &property_wire_snd_bytes_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_wire_snd_bytes_name, true);

	zval property_wire_rcv_bytes_default_value;
	ZVAL_UNDEF(&property_wire_rcv_bytes_default_value);
	zend_string *property_wire_rcv_bytes_name = zend_string_init("wire_rcv_bytes", sizeof("wire_rcv_bytes") - 1, true);
	zend_declare_typed_property(class_entry, property_wire_rcv_bytes_name, &property_wire_rcv_bytes_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_wire_rcv_bytes_name, true);

	zval property_wire_roundtrips_default_value;
	ZVAL_UNDEF(&property_wire_roundtrips_default_value);
	zend_string *property_wire_roundtrips_name = zend_string_init("wire_roundtrips", sizeof("wire_roundtrips") - 1, true);
	zend_declare_typed_property(class_entry, property_wire_roundtrips_name, &property_wire_roundtrips_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_wire_roundtrips_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Var_Info(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Var_Info", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval property_field_default_value;
	ZVAL_UNDEF(&property_field_default_value);
	zend_string *property_field_name = zend_string_init("field", sizeof("field") - 1, true);
	zend_declare_typed_property(class_entry, property_field_name, &property_field_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_field_name, true);

	zval property_alias_default_value;
	ZVAL_UNDEF(&property_alias_default_value);
	zend_string *property_alias_name = zend_string_init("alias", sizeof("alias") - 1, true);
	zend_declare_typed_property(class_entry, property_alias_name, &property_alias_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_alias_name, true);

	zval property_relation_default_value;
	ZVAL_UNDEF(&property_relation_default_value);
	zend_string *property_relation_name = zend_string_init("relation", sizeof("relation") - 1, true);
	zend_declare_typed_property(class_entry, property_relation_name, &property_relation_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_relation_name, true);

	zval property_type_str_default_value;
	ZVAL_UNDEF(&property_type_str_default_value);
	zend_string *property_type_str_name = zend_string_init("type_str", sizeof("type_str") - 1, true);
	zend_declare_typed_property(class_entry, property_type_str_name, &property_type_str_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_type_str_name, true);

	zval property_type_default_value;
	ZVAL_UNDEF(&property_type_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_TYPE), &property_type_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));

	zval property_subtype_default_value;
	ZVAL_UNDEF(&property_subtype_default_value);
	zend_string *property_subtype_name = zend_string_init("subtype", sizeof("subtype") - 1, true);
	zend_declare_typed_property(class_entry, property_subtype_name, &property_subtype_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_subtype_name, true);

	zval property_length_default_value;
	ZVAL_UNDEF(&property_length_default_value);
	zend_string *property_length_name = zend_string_init("length", sizeof("length") - 1, true);
	zend_declare_typed_property(class_entry, property_length_name, &property_length_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_length_name, true);

	zval property_scale_default_value;
	ZVAL_UNDEF(&property_scale_default_value);
	zend_string *property_scale_name = zend_string_init("scale", sizeof("scale") - 1, true);
	zend_declare_typed_property(class_entry, property_scale_name, &property_scale_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_scale_name, true);

	zval property_is_nullable_default_value;
	ZVAL_UNDEF(&property_is_nullable_default_value);
	zend_string *property_is_nullable_name = zend_string_init("is_nullable", sizeof("is_nullable") - 1, true);
	zend_declare_typed_property(class_entry, property_is_nullable_name, &property_is_nullable_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_is_nullable_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Statement_Statistics(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Statement_Statistics", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_insert_count_default_value;
	ZVAL_UNDEF(&property_insert_count_default_value);
	zend_string *property_insert_count_name = zend_string_init("insert_count", sizeof("insert_count") - 1, true);
	zend_declare_typed_property(class_entry, property_insert_count_name, &property_insert_count_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_insert_count_name, true);

	zval property_update_count_default_value;
	ZVAL_UNDEF(&property_update_count_default_value);
	zend_string *property_update_count_name = zend_string_init("update_count", sizeof("update_count") - 1, true);
	zend_declare_typed_property(class_entry, property_update_count_name, &property_update_count_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_update_count_name, true);

	zval property_delete_count_default_value;
	ZVAL_UNDEF(&property_delete_count_default_value);
	zend_string *property_delete_count_name = zend_string_init("delete_count", sizeof("delete_count") - 1, true);
	zend_declare_typed_property(class_entry, property_delete_count_name, &property_delete_count_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_delete_count_name, true);

	zval property_select_count_default_value;
	ZVAL_UNDEF(&property_select_count_default_value);
	zend_string *property_select_count_name = zend_string_init("select_count", sizeof("select_count") - 1, true);
	zend_declare_typed_property(class_entry, property_select_count_name, &property_select_count_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_select_count_name, true);

	zval property_affected_count_default_value;
	ZVAL_UNDEF(&property_affected_count_default_value);
	zend_string *property_affected_count_name = zend_string_init("affected_count", sizeof("affected_count") - 1, true);
	zend_declare_typed_property(class_entry, property_affected_count_name, &property_affected_count_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_affected_count_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Batch_Args(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Batch_Args", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_multi_error_default_value;
	ZVAL_UNDEF(&property_multi_error_default_value);
	zend_string *property_multi_error_name = zend_string_init("multi_error", sizeof("multi_error") - 1, true);
	zend_declare_typed_property(class_entry, property_multi_error_name, &property_multi_error_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_multi_error_name, true);

	zval property_record_counts_default_value;
	ZVAL_UNDEF(&property_record_counts_default_value);
	zend_string *property_record_counts_name = zend_string_init("record_counts", sizeof("record_counts") - 1, true);
	zend_declare_typed_property(class_entry, property_record_counts_name, &property_record_counts_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_record_counts_name, true);

	zval property_buffer_bytes_size_default_value;
	ZVAL_UNDEF(&property_buffer_bytes_size_default_value);
	zend_string *property_buffer_bytes_size_name = zend_string_init("buffer_bytes_size", sizeof("buffer_bytes_size") - 1, true);
	zend_declare_typed_property(class_entry, property_buffer_bytes_size_name, &property_buffer_bytes_size_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_buffer_bytes_size_name, true);

	zval property_detailed_errors_default_value;
	ZVAL_UNDEF(&property_detailed_errors_default_value);
	zend_string *property_detailed_errors_name = zend_string_init("detailed_errors", sizeof("detailed_errors") - 1, true);
	zend_declare_typed_property(class_entry, property_detailed_errors_name, &property_detailed_errors_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_detailed_errors_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Batch_Result(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Batch_Result", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_counts_default_value;
	ZVAL_UNDEF(&property_counts_default_value);
	zend_string *property_counts_name = zend_string_init("counts", sizeof("counts") - 1, true);
	zend_declare_typed_property(class_entry, property_counts_name, &property_counts_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_counts_name, true);

	zval property_errors_default_value;
	ZVAL_UNDEF(&property_errors_default_value);
	zend_string *property_errors_name = zend_string_init("errors", sizeof("errors") - 1, true);
	zend_declare_typed_property(class_entry, property_errors_name, &property_errors_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_errors_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Blob_Id(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Blob_Id", class_FireBird_Blob_Id_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Connect_Args(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Connect_Args", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_database_default_value;
	ZVAL_UNDEF(&property_database_default_value);
	zend_string *property_database_name = zend_string_init("database", sizeof("database") - 1, true);
	zend_declare_typed_property(class_entry, property_database_name, &property_database_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_database_name, true);

	zval property_user_name_default_value;
	ZVAL_UNDEF(&property_user_name_default_value);
	zend_string *property_user_name_name = zend_string_init("user_name", sizeof("user_name") - 1, true);
	zend_declare_typed_property(class_entry, property_user_name_name, &property_user_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_user_name_name, true);

	zval property_password_default_value;
	ZVAL_UNDEF(&property_password_default_value);
	zend_string *property_password_name = zend_string_init("password", sizeof("password") - 1, true);
	zend_declare_typed_property(class_entry, property_password_name, &property_password_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_password_name, true);

	zval property_role_name_default_value;
	ZVAL_UNDEF(&property_role_name_default_value);
	zend_string *property_role_name_name = zend_string_init("role_name", sizeof("role_name") - 1, true);
	zend_declare_typed_property(class_entry, property_role_name_name, &property_role_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_role_name_name, true);

	zval property_charset_default_value;
	ZVAL_UNDEF(&property_charset_default_value);
	zend_string *property_charset_name = zend_string_init("charset", sizeof("charset") - 1, true);
	zend_declare_typed_property(class_entry, property_charset_name, &property_charset_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_charset_name, true);

	zval property_num_buffers_default_value;
	ZVAL_UNDEF(&property_num_buffers_default_value);
	zend_string *property_num_buffers_name = zend_string_init("num_buffers", sizeof("num_buffers") - 1, true);
	zend_declare_typed_property(class_entry, property_num_buffers_name, &property_num_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_num_buffers_name, true);

	zval property_timeout_default_value;
	ZVAL_UNDEF(&property_timeout_default_value);
	zend_string *property_timeout_name = zend_string_init("timeout", sizeof("timeout") - 1, true);
	zend_declare_typed_property(class_entry, property_timeout_name, &property_timeout_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_timeout_name, true);

	zval property_process_name_default_value;
	ZVAL_UNDEF(&property_process_name_default_value);
	zend_string *property_process_name_name = zend_string_init("process_name", sizeof("process_name") - 1, true);
	zend_declare_typed_property(class_entry, property_process_name_name, &property_process_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_process_name_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Create_Args(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Create_Args", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_database_default_value;
	ZVAL_UNDEF(&property_database_default_value);
	zend_string *property_database_name = zend_string_init("database", sizeof("database") - 1, true);
	zend_declare_typed_property(class_entry, property_database_name, &property_database_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_database_name, true);

	zval property_user_name_default_value;
	ZVAL_UNDEF(&property_user_name_default_value);
	zend_string *property_user_name_name = zend_string_init("user_name", sizeof("user_name") - 1, true);
	zend_declare_typed_property(class_entry, property_user_name_name, &property_user_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_user_name_name, true);

	zval property_password_default_value;
	ZVAL_UNDEF(&property_password_default_value);
	zend_string *property_password_name = zend_string_init("password", sizeof("password") - 1, true);
	zend_declare_typed_property(class_entry, property_password_name, &property_password_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_password_name, true);

	zval property_set_db_charset_default_value;
	ZVAL_UNDEF(&property_set_db_charset_default_value);
	zend_string *property_set_db_charset_name = zend_string_init("set_db_charset", sizeof("set_db_charset") - 1, true);
	zend_declare_typed_property(class_entry, property_set_db_charset_name, &property_set_db_charset_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_set_db_charset_name, true);

	zval property_sweep_interval_default_value;
	ZVAL_UNDEF(&property_sweep_interval_default_value);
	zend_string *property_sweep_interval_name = zend_string_init("sweep_interval", sizeof("sweep_interval") - 1, true);
	zend_declare_typed_property(class_entry, property_sweep_interval_name, &property_sweep_interval_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_sweep_interval_name, true);

	zval property_set_page_buffers_default_value;
	ZVAL_UNDEF(&property_set_page_buffers_default_value);
	zend_string *property_set_page_buffers_name = zend_string_init("set_page_buffers", sizeof("set_page_buffers") - 1, true);
	zend_declare_typed_property(class_entry, property_set_page_buffers_name, &property_set_page_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_set_page_buffers_name, true);

	zval property_page_size_default_value;
	ZVAL_UNDEF(&property_page_size_default_value);
	zend_string *property_page_size_name = zend_string_init("page_size", sizeof("page_size") - 1, true);
	zend_declare_typed_property(class_entry, property_page_size_name, &property_page_size_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_page_size_name, true);

	zval property_force_write_default_value;
	ZVAL_UNDEF(&property_force_write_default_value);
	zend_string *property_force_write_name = zend_string_init("force_write", sizeof("force_write") - 1, true);
	zend_declare_typed_property(class_entry, property_force_write_name, &property_force_write_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_force_write_name, true);

	zval property_overwrite_default_value;
	ZVAL_UNDEF(&property_overwrite_default_value);
	zend_string *property_overwrite_name = zend_string_init("overwrite", sizeof("overwrite") - 1, true);
	zend_declare_typed_property(class_entry, property_overwrite_name, &property_overwrite_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_overwrite_name, true);

	zval property_timeout_default_value;
	ZVAL_UNDEF(&property_timeout_default_value);
	zend_string *property_timeout_name = zend_string_init("timeout", sizeof("timeout") - 1, true);
	zend_declare_typed_property(class_entry, property_timeout_name, &property_timeout_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_timeout_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Service_Connect_Args(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Service_Connect_Args", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_service_name_default_value;
	ZVAL_UNDEF(&property_service_name_default_value);
	zend_string *property_service_name_name = zend_string_init("service_name", sizeof("service_name") - 1, true);
	zend_declare_typed_property(class_entry, property_service_name_name, &property_service_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_service_name_name, true);

	zval property_user_name_default_value;
	ZVAL_UNDEF(&property_user_name_default_value);
	zend_string *property_user_name_name = zend_string_init("user_name", sizeof("user_name") - 1, true);
	zend_declare_typed_property(class_entry, property_user_name_name, &property_user_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_user_name_name, true);

	zval property_password_default_value;
	ZVAL_UNDEF(&property_password_default_value);
	zend_string *property_password_name = zend_string_init("password", sizeof("password") - 1, true);
	zend_declare_typed_property(class_entry, property_password_name, &property_password_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_password_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Fb_Exception(zend_class_entry *class_entry_Exception)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Fb_Exception", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_Exception, 0);

	zval property_file_ext_default_value;
	ZVAL_UNDEF(&property_file_ext_default_value);
	zend_string *property_file_ext_name = zend_string_init("file_ext", sizeof("file_ext") - 1, true);
	zend_declare_typed_property(class_entry, property_file_ext_name, &property_file_ext_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_file_ext_name, true);

	zval property_line_ext_default_value;
	ZVAL_UNDEF(&property_line_ext_default_value);
	zend_string *property_line_ext_name = zend_string_init("line_ext", sizeof("line_ext") - 1, true);
	zend_declare_typed_property(class_entry, property_line_ext_name, &property_line_ext_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_line_ext_name, true);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Fb_Value_Exception(zend_class_entry *class_entry_FireBird_Fb_Exception)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Fb_Value_Exception", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_FireBird_Fb_Exception, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Fb_Logic_Exception(zend_class_entry *class_entry_FireBird_Fb_Exception)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Fb_Logic_Exception", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_FireBird_Fb_Exception, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FireBird_Fb_Server_Exception(zend_class_entry *class_entry_FireBird_Fb_Exception)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "FireBird", "Fb_Server_Exception", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_FireBird_Fb_Exception, ZEND_ACC_FINAL);

	zval property_sqlstate_default_value;
	ZVAL_UNDEF(&property_sqlstate_default_value);
	zend_string *property_sqlstate_name = zend_string_init("sqlstate", sizeof("sqlstate") - 1, true);
	zend_declare_typed_property(class_entry, property_sqlstate_name, &property_sqlstate_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_sqlstate_name, true);

	zval property_status_default_value;
	ZVAL_UNDEF(&property_status_default_value);
	zend_string *property_status_name = zend_string_init("status", sizeof("status") - 1, true);
	zend_declare_typed_property(class_entry, property_status_name, &property_status_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_status_name, true);

	zval property_warnings_default_value;
	ZVAL_UNDEF(&property_warnings_default_value);
	zend_string *property_warnings_name = zend_string_init("warnings", sizeof("warnings") - 1, true);
	zend_declare_typed_property(class_entry, property_warnings_name, &property_warnings_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_warnings_name, true);

	return class_entry;
}
