AUTOMAKE_OPTIONS = subdir-objects

AM_CPPFLAGS = \
	-I../include -I$(top_srcdir)/include \
	-I../common -I$(top_srcdir)/common \
	@LIBCERROR_CPPFLAGS@ \
	@LIBCTHREADS_CPPFLAGS@ \
	@LIBCDATA_CPPFLAGS@ \
	@LIBCLOCALE_CPPFLAGS@ \
	@LIBCNOTIFY_CPPFLAGS@ \
	@LIBCSPLIT_CPPFLAGS@ \
	@LIBUNA_CPPFLAGS@ \
	@LIBCFILE_CPPFLAGS@ \
	@LIBCPATH_CPPFLAGS@ \
	@LIBBFIO_CPPFLAGS@ \
	@LIBFCACHE_CPPFLAGS@ \
	@LIBFDATA_CPPFLAGS@ \
	@LIBFDATETIME_CPPFLAGS@ \
	@LIBFGUID_CPPFLAGS@ \
	@LIBCRYPTO_CPPFLAGS@ \
	@LIBHMAC_CPPFLAGS@ \
	@PTHREAD_CPPFLAGS@ \
	@LIBFSEXT_DLL_IMPORT@

BUILT_SOURCES = package.m4

check_AUTOTESTS = \
	test_library \
	test_manpages \
	test_tools

if HAVE_PYTHON_TESTS
check_AUTOTESTS += test_python_module
endif

check_SCRIPTS = \
	pyfsext_test_support.py \
	pyfsext_test_volume.py

check_PROGRAMS = \
	fsext_test_attribute_values \
	fsext_test_attributes_block \
	fsext_test_bitmap \
	fsext_test_block \
	fsext_test_block_data \
	fsext_test_block_data_handle \
	fsext_test_block_stream \
	fsext_test_block_vector \
	fsext_test_buffer_data_handle \
	fsext_test_checksum \
	fsext_test_directory \
	fsext_test_directory_entry \
	fsext_test_error \
	fsext_test_extended_attribute \
	fsext_test_extent \
	fsext_test_extent_index \
	fsext_test_extents \
	fsext_test_extents_footer \
	fsext_test_extents_header \
	fsext_test_file_entry \
	fsext_test_group_descriptor \
	fsext_test_inode \
	fsext_test_inode_table \
	fsext_test_io_handle \
	fsext_test_notify \
	fsext_test_superblock \
	fsext_test_support \
	fsext_test_tools_digest_hash \
	fsext_test_tools_getopt \
	fsext_test_tools_info_handle \
	fsext_test_tools_mount_file_entry \
	fsext_test_tools_mount_file_system \
	fsext_test_tools_mount_handle \
	fsext_test_tools_mount_path_string \
	fsext_test_tools_output \
	fsext_test_tools_signal \
	fsext_test_volume

fsext_test_attribute_values_SOURCES = \
	fsext_test_attribute_values.c \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_attribute_values_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_attributes_block_SOURCES = \
	fsext_test_attributes_block.c \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_attributes_block_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_bitmap_SOURCES = \
	fsext_test_bitmap.c \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_bitmap_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_block_SOURCES = \
	fsext_test_block.c \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_block_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_block_data_SOURCES = \
	fsext_test_block_data.c \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_unused.h

fsext_test_block_data_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_block_data_handle_SOURCES = \
	fsext_test_block_data_handle.c \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_block_data_handle_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_block_stream_SOURCES = \
	fsext_test_block_stream.c \
	fsext_test_libcerror.h \
	fsext_test_libfdata.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_block_stream_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_block_vector_SOURCES = \
	fsext_test_block_vector.c \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libfcache.h \
	fsext_test_libfdata.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_block_vector_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_buffer_data_handle_SOURCES = \
	fsext_test_buffer_data_handle.c \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_buffer_data_handle_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_checksum_SOURCES = \
	fsext_test_checksum.c \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_unused.h

fsext_test_checksum_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_directory_SOURCES = \
	fsext_test_directory.c \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_directory_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_directory_entry_SOURCES = \
	fsext_test_directory_entry.c \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_directory_entry_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_error_SOURCES = \
	fsext_test_error.c \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_unused.h

fsext_test_error_LDADD = \
	../libfsext/libfsext.la

fsext_test_extended_attribute_SOURCES = \
	fsext_test_extended_attribute.c \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_extended_attribute_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_extent_SOURCES = \
	fsext_test_extent.c \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_extent_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_extent_index_SOURCES = \
	fsext_test_extent_index.c \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_extent_index_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_extents_SOURCES = \
	fsext_test_extents.c \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_extents_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_extents_footer_SOURCES = \
	fsext_test_extents_footer.c \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_extents_footer_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_extents_header_SOURCES = \
	fsext_test_extents_header.c \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_extents_header_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_file_entry_SOURCES = \
	fsext_test_file_entry.c \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_file_entry_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_group_descriptor_SOURCES = \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_group_descriptor.c \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_group_descriptor_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_inode_SOURCES = \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_inode.c \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libfcache.h \
	fsext_test_libfdata.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_inode_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_inode_table_SOURCES = \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_inode_table.c \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_inode_table_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_io_handle_SOURCES = \
	fsext_test_io_handle.c \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_unused.h

fsext_test_io_handle_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_notify_SOURCES = \
	fsext_test_function_hooks.c fsext_test_function_hooks.h \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_notify.c \
	fsext_test_unused.h

fsext_test_notify_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_superblock_SOURCES = \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_superblock.c \
	fsext_test_unused.h

fsext_test_superblock_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_support_SOURCES = \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_getopt.c fsext_test_getopt.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libcnotify.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_support.c \
	fsext_test_unused.h

fsext_test_support_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_tools_digest_hash_SOURCES = \
	../fsexttools/digest_hash.c ../fsexttools/digest_hash.h \
	fsext_test_libcerror.h \
	fsext_test_macros.h \
	fsext_test_tools_digest_hash.c \
	fsext_test_unused.h

fsext_test_tools_digest_hash_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@

fsext_test_tools_getopt_SOURCES = \
	../fsexttools/fsexttools_getopt.c ../fsexttools/fsexttools_getopt.h \
	fsext_test_macros.h \
	fsext_test_tools_getopt.c \
	fsext_test_unused.h

fsext_test_tools_getopt_LDADD = \
	../libfsext/libfsext.la

fsext_test_tools_info_handle_SOURCES = \
	../fsexttools/digest_hash.c ../fsexttools/digest_hash.h \
	../fsexttools/info_handle.c ../fsexttools/info_handle.h \
	fsext_test_libcerror.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_tools_image.c fsext_test_tools_image.h \
	fsext_test_tools_info_handle.c \
	fsext_test_unused.h

fsext_test_tools_info_handle_LDADD = \
	@LIBHMAC_LIBADD@ \
	@LIBFGUID_LIBADD@ \
	@LIBFDATETIME_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@ \
	@LIBCRYPTO_LIBADD@ \
	@LIBDL_LIBADD@

fsext_test_tools_mount_file_entry_SOURCES = \
	../fsexttools/mount_file_entry.c ../fsexttools/mount_file_entry.h \
	../fsexttools/mount_file_system.c ../fsexttools/mount_file_system.h \
	../fsexttools/mount_path_string.c ../fsexttools/mount_path_string.h \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libcpath.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_tools_image.c fsext_test_tools_image.h \
	fsext_test_tools_mount_file_entry.c \
	fsext_test_unused.h

fsext_test_tools_mount_file_entry_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsext_test_tools_mount_file_system_SOURCES = \
	../fsexttools/mount_file_system.c ../fsexttools/mount_file_system.h \
	../fsexttools/mount_path_string.c ../fsexttools/mount_path_string.h \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libcpath.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_tools_image.c fsext_test_tools_image.h \
	fsext_test_tools_mount_file_system.c \
	fsext_test_unused.h

fsext_test_tools_mount_file_system_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsext_test_tools_mount_handle_SOURCES = \
	../fsexttools/mount_file_entry.c ../fsexttools/mount_file_entry.h \
	../fsexttools/mount_file_system.c ../fsexttools/mount_file_system.h \
	../fsexttools/mount_handle.c ../fsexttools/mount_handle.h \
	../fsexttools/mount_path_string.c ../fsexttools/mount_path_string.h \
	fsext_test_libcerror.h \
	fsext_test_libcpath.h \
	fsext_test_libfsext.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_tools_image.c fsext_test_tools_image.h \
	fsext_test_tools_mount_handle.c \
	fsext_test_unused.h

fsext_test_tools_mount_handle_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsext_test_tools_mount_path_string_SOURCES = \
	../fsexttools/mount_path_string.c ../fsexttools/mount_path_string.h \
	fsext_test_libcerror.h \
	fsext_test_libcpath.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_tools_mount_path_string.c \
	fsext_test_unused.h

fsext_test_tools_mount_path_string_LDADD = \
	@LIBUNA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsext_test_tools_output_SOURCES = \
	../fsexttools/fsexttools_output.c ../fsexttools/fsexttools_output.h \
	fsext_test_libcerror.h \
	fsext_test_macros.h \
	fsext_test_tools_output.c \
	fsext_test_unused.h

fsext_test_tools_output_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@

fsext_test_tools_signal_SOURCES = \
	../fsexttools/fsexttools_signal.c ../fsexttools/fsexttools_signal.h \
	fsext_test_function_hooks.c fsext_test_function_hooks.h \
	fsext_test_libcerror.h \
	fsext_test_macros.h \
	fsext_test_tools_signal.c \
	fsext_test_unused.h

fsext_test_tools_signal_LDADD = \
	../libfsext/libfsext.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsext_test_volume_SOURCES = \
	fsext_test_functions.c fsext_test_functions.h \
	fsext_test_getopt.c fsext_test_getopt.h \
	fsext_test_libbfio.h \
	fsext_test_libcerror.h \
	fsext_test_libclocale.h \
	fsext_test_libcnotify.h \
	fsext_test_libfsext.h \
	fsext_test_libuna.h \
	fsext_test_macros.h \
	fsext_test_memory.c fsext_test_memory.h \
	fsext_test_volume.c \
	fsext_test_unused.h

fsext_test_volume_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsext/libfsext.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

AUTOM4TE = autom4te
AUTOTEST = $(AUTOM4TE) --language=autotest

SUFFIXES = .at

.at:
	$(AM_V_GEN)rm -f $@ $@.tmp; \
	$(AUTOTEST) -I '$(srcdir)' -o $@.tmp $< && \
	mv $@.tmp $@

atconfig: $(top_builddir)/config.status
	cd $(top_builddir) && $(SHELL) ./config.status tests/$@

check-build: $(check_PROGRAMS)

check-local: $(check_AUTOTESTS)
	@fail=0; \
	for test_suite in $(check_AUTOTESTS); do \
		$(AM_TESTS_ENVIRONMENT) $(SHELL) "./$$test_suite" $(TESTSUITEFLAGS) || fail=1; \
		echo ""; \
	done; \
	exit $$fail

clean-local:
	for test_suite in $(check_AUTOTESTS); do \
		test ! -f "$$test_suite" || $(SHELL) "./$$test_suite" --clean; \
	done

package.m4: $(top_srcdir)/configure.ac
	$(AM_V_GEN):; \
	{ \
	  echo 'm4_define([AT_PACKAGE_NAME], [$(PACKAGE_NAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_TARNAME], [$(PACKAGE_TARNAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_VERSION], [$(PACKAGE_VERSION)])' ; \
	  echo 'm4_define([AT_PACKAGE_STRING], [$(PACKAGE_STRING)])' ; \
	  echo 'm4_define([AT_PACKAGE_BUGREPORT], [$(PACKAGE_BUGREPORT)])' ; \
	} > $@

test_inputs_libfsext.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) libfsext

test_inputs_pyfsext.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) pyfsext

test_inputs_fsextinfo.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) fsextinfo

test_inputs_fsextinfo_fs.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) fsextinfo_fs

test_library: \
	package.m4 \
	test_inputs_libfsext.at \
	test_library.at \
	test_macros.at

test_manpages: \
	package.m4 \
	test_manpages.at

test_python_module: \
	package.m4 \
	test_inputs_pyfsext.at \
	test_macros.at \
	test_python_module.at

test_tools: \
	package.m4 \
	test_inputs_fsextinfo.at \
	test_inputs_fsextinfo_fs.at \
	test_macros.at \
	test_tools.at

EXTRA_DIST = \
	$(check_SCRIPTS) \
	generate_test_inputs.sh \
	package.m4 \
	test_library.at \
	test_macros.at \
	test_manpages.at \
	test_python_module.at \
	test_tools.at

CLEANFILES = \
	$(check_AUTOTESTS) \
	*.exe \
	*.tmp \
	notify_stream.log \
	test_inputs_*.at

DISTCLEANFILES = \
	*.log \
	atconfig \
	Makefile \
	Makefile.in

