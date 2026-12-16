// SPDX-FileCopyrightText: Simon A. F. Lund <os@safl.dk>
// SPDX-FileCopyrightText: Stichting DuckDB Foundation
//
// SPDX-License-Identifier: MIT

#define DUCKDB_EXTENSION_MAIN

#include "xnvme_usfs_extension.hpp"

#include "xnvme_usfs_filesystem.hpp"
#include "duckdb.hpp"
#include "duckdb/main/config.hpp"
#include "duckdb/main/database.hpp"

namespace duckdb {

static void LoadInternal(ExtensionLoader &loader) {
	auto &db = loader.GetDatabaseInstance();
	auto &config = DBConfig::GetConfig(db);

	config.AddExtensionOption(
	    "xnvme_usfs_socket_dir",
	    "Directory holding the sockets of the pools' servers, <pool>.sock; defaults to XNVME_USFS_SOCKET_DIR",
	    LogicalType::VARCHAR, Value(xnvme_usfs::DefaultSocketDir()));
	config.AddExtensionOption(
	    "xnvme_usfs_backend",
	    "xNVMe backend the pool members are opened with: upcie, io_uring, io_uring_direct or "
	    "io_uring_cmd; defaults to XNVME_USFS_BACKEND",
	    LogicalType::VARCHAR, Value(xnvme_usfs::DefaultBackend()), [](ClientContext &, SetScope, Value &parameter) {
		    // Said when the setting is set: a pool is connected to at its first use
		    auto backend = parameter.ToString();
		    if (backend != "upcie" && backend != "io_uring" && backend != "io_uring_direct" &&
		        backend != "io_uring_cmd") {
			    throw InvalidInputException("xnvme usfs: backend '%s' is not available; 'upcie', 'io_uring', "
			                                "'io_uring_direct' and 'io_uring_cmd' are",
			                                backend);
		    }
	    });

	config.AddExtensionOption("xnvme_usfs_homi_id",
	                          "HOMI id of the server holding the pool's controllers under uPCIe; defaults to "
	                          "XNVME_USFS_HOMI_ID",
	                          LogicalType::UINTEGER, Value::UINTEGER(xnvme_usfs::DefaultHomiId()));

	FileSystem::GetFileSystem(db).RegisterSubSystem(make_uniq<xnvme_usfs::XnvmeUsfsFileSystem>());
	xnvme_usfs::RegisterPoolFunctions(loader);
}

void XnvmeUsfsExtension::Load(ExtensionLoader &loader) {
	LoadInternal(loader);
}

std::string XnvmeUsfsExtension::Name() {
	return "xnvme_usfs";
}

std::string XnvmeUsfsExtension::Version() const {
#ifdef EXT_VERSION_XNVME_USFS
	return EXT_VERSION_XNVME_USFS;
#else
	return "";
#endif
}

} // namespace duckdb

extern "C" {

DUCKDB_CPP_EXTENSION_ENTRY(xnvme_usfs, loader) {
	duckdb::LoadInternal(loader);
}
}
