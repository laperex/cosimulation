#pragma once

#include <dlfcn.h>
#include <functional>
#include <print>
#include <format>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <ostream>
#include <set>
#include <stdexcept>
#include <string>
#include <sys/types.h>
#include <vector>

#include "xsi.h"

namespace xviv {
	struct xsi_handle {
	private:
		typedef void* handle_type;
		typedef void* symbol_type;

		handle_type _lib = nullptr;
		std::string _path = "";
		std::string _error = "";
		bool _retain = false;

		xsiHandle _design_handle = nullptr;

		t_fp_xsi_open _xsi_open_t;
		t_fp_xsi_get_port_number _xsi_get_port_number_t;
		t_fp_xsi_get_port_name _xsi_get_port_name_t;
		t_fp_xsi_put_value _xsi_put_value_t;
		t_fp_xsi_get_value _xsi_get_value_t;
		t_fp_xsi_run _xsi_run_t;
		t_fp_xsi_restart _xsi_restart_t;
		t_fp_xsi_get_int _xsi_get_int_t;
		t_fp_xsi_get_int_port _xsi_get_int_port_t;
		t_fp_xsi_get_str_port _xsi_get_str_port_t;
		t_fp_xsi_get_status _xsi_get_status_t;
		t_fp_xsi_get_error_info _xsi_get_error_info_t;
		t_fp_xsi_trace_all _xsi_trace_all_t;
		t_fp_xsi_close _xsi_close_t;
		t_fp_xsi_get_time _xsi_get_time_t;
		t_fp_xsi_generate_waveform _xsi_generate_waveform_t;

		void _unload() {
			if (_lib) {
				if (!_retain) {
					dlclose(_lib);
				}

				_lib = 0;
			}

			_error.clear();
		}

		bool _load_impl(const std::string& path, std::string& msg) {
			_lib = dlopen(path.c_str(), RTLD_LAZY);

			char *err = dlerror();
			if (err != NULL) {
				msg = err;

				return false;
			}

			return true;
		}

		bool _load(const std::string& path) {
			_unload();

			_retain = false;

			if (path.empty()) {
				_error = "Failed to load shared library. Path of the shared library is not specified.";
				return false;
			}

			std::string msg;

			if (_load_impl(path, msg)) {
				_path = path;
				_error.clear();

				return true;
			} else {
				_error = "Failed to load shared library \"" + path + "\". " + msg;

				return false;
			}
		}

		bool _getsymbol(const std::string& name, symbol_type& sym) {
			std::string msg;
			bool ok = true;

			if (_lib == 0) {
				msg = "The shared library is not loaded.";
				ok = false;
			} else {
				dlerror();
				sym = (void *)dlsym(_lib, name.c_str());
				char *err = dlerror();
				if (err != NULL) {
					msg = err;
					ok = false;
				}
			}

			if (ok) {
				_error.clear();
			}
			else {
				_error = "Failed to obtain symbol \"" + name + "\" from shared library. " + msg;
			}

			return ok;
		}

		symbol_type _getfunction(const std::string& name) {
			symbol_type sym = NULL;
			return _getsymbol(name, sym) ? sym : NULL;
		}

		bool _init_lib(char* xsimk_so_file) {
			if (!_load(xsimk_so_file)) {
				std::cerr << "Could not load library [" << xsimk_so_file << "] :" << _error << "\n";
				return false;
			}

			this->_xsi_open_t = (t_fp_xsi_open) this->_getfunction("xsi_open");
			if (!this->_xsi_open_t) {
				return false;
			}
			this->_xsi_get_port_number_t = (t_fp_xsi_get_port_number) this->_getfunction("xsi_get_port_number");
			if (!this->_xsi_get_port_number_t) {
				return false;
			}
			this->_xsi_get_port_name_t = (t_fp_xsi_get_port_name) this->_getfunction("xsi_get_port_name");
			if (!this->_xsi_get_port_name_t) {
				return false;
			}
			this->_xsi_put_value_t = (t_fp_xsi_put_value) this->_getfunction("xsi_put_value");
			if (!this->_xsi_put_value_t) {
				return false;
			}
			this->_xsi_get_value_t = (t_fp_xsi_get_value) this->_getfunction("xsi_get_value");
			if (!this->_xsi_get_value_t) {
				return false;
			}
			this->_xsi_run_t = (t_fp_xsi_run) this->_getfunction("xsi_run");
			if (!this->_xsi_run_t) {
				return false;
			}
			this->_xsi_restart_t = (t_fp_xsi_restart) this->_getfunction("xsi_restart");
			if (!this->_xsi_restart_t) {
				return false;
			}
			this->_xsi_get_int_t = (t_fp_xsi_get_int) this->_getfunction("xsi_get_int");
			if (!this->_xsi_get_int_t) {
				return false;
			}
			this->_xsi_get_int_port_t = (t_fp_xsi_get_int_port) this->_getfunction("xsi_get_int_port");
			if (!this->_xsi_get_int_port_t) {
				return false;
			}
			this->_xsi_get_str_port_t = (t_fp_xsi_get_str_port) this->_getfunction("xsi_get_str_port");
			if (!this->_xsi_get_str_port_t) {
				return false;
			}
			this->_xsi_get_status_t = (t_fp_xsi_get_status) this->_getfunction("xsi_get_status");
			if (!this->_xsi_get_status_t) {
				return false;
			}
			this->_xsi_get_error_info_t = (t_fp_xsi_get_error_info) this->_getfunction("xsi_get_error_info");
			if (!this->_xsi_get_error_info_t) {
				return false;
			}
			this->_xsi_trace_all_t = (t_fp_xsi_trace_all) this->_getfunction("xsi_trace_all");
			if (!this->_xsi_trace_all_t) {
				return false;
			}
			this->_xsi_close_t = (t_fp_xsi_close) this->_getfunction("xsi_close");
			if (!this->_xsi_close_t) {
				return false;
			}
			this->_xsi_get_time_t = (t_fp_xsi_get_time) this->_getfunction("xsi_get_time");
			if (!this->_xsi_get_time_t) {
				return false;
			}
			this->_xsi_generate_waveform_t = (t_fp_xsi_generate_waveform) this->_getfunction("xsi_generate_waveform");
			if (!this->_xsi_generate_waveform_t) {
				return false;
			}

			return true;
		}

	public:
		xsi_handle() {}
		~xsi_handle() {
			_unload();
		}
		xsi_handle(const xsi_handle&);
		xsi_handle& operator=(const xsi_handle&);

		void retain() { _retain = true; }

		bool initialize(char* xsimk_so_file, char* wdb_file, char* xsim_dir, char* log_file = nullptr) {
			s_xsi_setup_info info = {
				.logFileName = log_file,
				.wdbFileName = wdb_file,
				.xsimDir = xsim_dir,
			};

			if (!_init_lib(xsimk_so_file)) {
				return false;
			}

			if (!xsi_open(&info)) {
				throw std::runtime_error("XSI: Invalid handle");
				return false;
			}

			return true;
		}

		bool xsi_open(p_xsi_setup_info setup_info) {
			assert(_design_handle == nullptr);
			_design_handle = this->_xsi_open_t(setup_info);
			return _design_handle != nullptr;
		}

		XSI_INT32 xsi_get_port_number(const char* port_name) const {
			return this->_xsi_get_port_number_t(_design_handle, port_name);
		}

		const char* xsi_get_port_name(XSI_INT32 port_number) const {
			return this->_xsi_get_port_name_t(_design_handle, port_number);
		}

		void xsi_put_value(XSI_INT32 port_number,  void* port_value) const {
			this->_xsi_put_value_t(_design_handle, port_number, port_value);
		}

		void  xsi_get_value(XSI_INT32 port_number, void* port_value) const {
			this->_xsi_get_value_t(_design_handle, port_number, port_value);
		}

		void xsi_run(XSI_UINT64 time_ticks) const {
			this->_xsi_run_t(_design_handle, time_ticks);
		}

		void xsi_restart() const {
			this->_xsi_restart_t(_design_handle);
		}

		XSI_INT32 xsi_get_int(XSI_INT32 property) const {
			return this->_xsi_get_int_t(_design_handle, property);
		}

		XSI_INT32 xsi_get_int_port(XSI_INT32 port_number, XSI_INT32 property) const {
			return this->_xsi_get_int_port_t(_design_handle, port_number, property);
		}

		const char* xsi_get_str_port(XSI_INT32 port_number, XSI_INT32 property) const {
			return this->_xsi_get_str_port_t(_design_handle, port_number, property);
		}

		XSI_INT32 xsi_get_status() const {
			return this->_xsi_get_status_t(_design_handle);
		}

		const char* xsi_get_error_info() const {
			return this->_xsi_get_error_info_t(_design_handle);
		}

		void xsi_trace_all() const {
			this->_xsi_trace_all_t(_design_handle);
		}

		void xsi_close() const {
			this->_xsi_close_t(_design_handle);
		}

		XSI_UINT64 xsi_get_time() const {
			return this->_xsi_get_time_t(_design_handle);
		}

		void xsi_generate_waveform(XSI_INT32 port_number, XSI_UINT64 repeatcycle_time_ticks,  XSI_UINT64 cancel_time_tick,  s_xsi_waveform* waveform) const {
			this->_xsi_generate_waveform_t(_design_handle, port_number, repeatcycle_time_ticks, cancel_time_tick, waveform);
		}
	};
}