// SPDX-FileCopyrightText: Simon A. F. Lund <os@safl.dk>
//
// SPDX-License-Identifier: MIT

#pragma once

#include "xnvme_usfs.hpp"
#include "duckdb.hpp"
#include "duckdb/common/file_opener.hpp"

namespace duckdb {
namespace xnvme_usfs {

//! The process's session with a pool's server, made on first use. The opener carries xnvme_usfs_socket_dir,
//! xnvme_usfs_backend and xnvme_usfs_homi_id; DuckDB's storage opens files without one, and those reuse the pool's
//! session or the defaults.
std::shared_ptr<::xnvme::fs::Session> GetSession(const string &pool, optional_ptr<FileOpener> opener);

//! A failed call of xnvme usfs as the DuckDB exception DuckDB expects for its errno.
[[noreturn]] void Raise(const std::system_error &err);

//! The default of xnvme_usfs_socket_dir: XNVME_USFS_SOCKET_DIR, else /run/xnvme-usfs.
string DefaultSocketDir();
//! The default of xnvme_usfs_backend: XNVME_USFS_BACKEND, else upcie.
string DefaultBackend();
//! The default of xnvme_usfs_homi_id: XNVME_USFS_HOMI_ID, else 0.
uint32_t DefaultHomiId();

} // namespace xnvme_usfs
} // namespace duckdb
