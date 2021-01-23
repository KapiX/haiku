/*
 * Copyright 2020, Haiku, Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Authors:
 *		Kacper Kasper <kacperkasper@gmail.com>
 */

#include <KernelExport.h>
#include <Drivers.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <device_manager.h>
#include <kernel.h>
#include <lock.h>

extern "C"
{
#include <dev/nvmm/nvmm.h>
}

#define TRACE_NVMM
#ifdef TRACE_NVMM
#define TRACE(x...) dprintf("nvmm: " x)
#else
#define TRACE(x...) ;
#endif
#define TRACE_ALWAYS(x...) dprintf("nvmm: " x)
#define TRACE_ERROR(x...) dprintf("\33[33mnvmm:\33[0m " x)
#define CALLED() TRACE("CALLED %s\n", __PRETTY_FUNCTION__)

#define NVMM_DRIVER_MODULE_NAME "drivers/nvmm/driver_v1"
#define NVMM_DEVICE_MODULE_NAME "drivers/nvmm/device_v1"

/*static device_manager_info *sDeviceManager;

struct nvmm_driver_info
{
	device_node* node;
};*/

struct nvmm_impl;

static const struct nvmm_impl *nvmm_impl_list[] = {
#if defined(__x86_64__) && 0
	&nvmm_x86_svm,	/* x86 AMD SVM */
	&nvmm_x86_vmx	/* x86 Intel VMX */
#endif
};


//  #pragma mark - device API
/*
static status_t
nvmm_init_device(void* info, void** cookie)
{
	return B_OK;
}


static void
nvmm_uninit_device(void* cookie)
{
}
*/

static status_t
nvmm_open(const char *name, uint32 flags, void **cookie)
{
	TRACE("open(\"%s\")\n", name);
	return B_OK;
}


static status_t
nvmm_read(void *cookie, off_t position, void *_buffer, size_t *_numBytes)
{
	TRACE("read(%Ld, %d)\n", position, *_numBytes);

	/*MutexLocker locker(&sRandomLock);
	return sRandomModule->read(sRandomCookie, _buffer, _numBytes);*/
	return B_OK;
}


static status_t
nvmm_write(void *cookie, off_t position, const void *buffer, size_t *_numBytes)
{
	TRACE("write(%Ld, %d)\n", position, *_numBytes);
	/*MutexLocker locker(&sRandomLock);
	if (sRandomModule->write == NULL) {
		*_numBytes = 0;
		return EINVAL;
	}
	return sRandomModule->write(sRandomCookie, buffer, _numBytes);*/
	return B_OK;
}


static status_t
nvmm_ioctl(void *cookie, uint32 op, void *arg, size_t length)
{
	TRACE("ioctl(%ld)\n", op);
	return B_ERROR;
}


static status_t
nvmm_close(void *cookie)
{
	TRACE("close()\n");
	return B_OK;
}


static status_t
nvmm_free(void *cookie)
{
	TRACE("free()\n");
	return B_OK;
}


//	#pragma mark - driver module API

/*
static float
nvmm_supports_device(device_node* parent)
{
	CALLED();

	const char *bus;

	if (sDeviceManager->get_attr_string(parent, B_DEVICE_BUS, &bus, false))
		return B_ERROR;

	if (strcmp(bus, "generic"))
		return 0.0;

	return 1.0;
}


static status_t
nvmm_register_device(device_node* parent)
{
	CALLED();

	device_attr attrs[] = {
		{B_DEVICE_PRETTY_NAME, B_STRING_TYPE,
			{string: "NVMM Virtualization Device"}},
		{ NULL }
	};

	return sDeviceManager->register_node(parent, NVMM_DRIVER_MODULE_NAME,
		attrs, NULL, NULL);
}


static status_t
nvmm_init_driver(device_node* node, void** cookie)
{
	CALLED();

	nvmm_driver_info* info = new nvmm_driver_info;
	if (info == NULL)
		return B_NO_MEMORY;
	
	info->node = node;

	*cookie = info;
	return B_OK;
}


static void
nvmm_uninit_driver(void* cookie)
{
	CALLED();

	nvmm_driver_info* info = (nvmm_driver_info*)cookie;
	delete info;
}


static status_t
nvmm_register_child_devices(void* cookie)
{
	CALLED();

	nvmm_driver_info* info = (nvmm_driver_info*)cookie;

	status_t status = sDeviceManager->publish_device(info->node, "nvmm",
		NVMM_DEVICE_MODULE_NAME);

	return status;
}


//  #pragma mark -


static status_t
std_ops(int32 op, ...)
{
	switch (op) {
		case B_MODULE_INIT:
		case B_MODULE_UNINIT:
			return B_OK;

		default:
			break;
	}

	return B_ERROR;
}


module_dependency module_dependencies[] = {
	{B_DEVICE_MANAGER_MODULE_NAME, (module_info **)&sDeviceManager},
	{}};

struct device_module_info sNvmmDevice = {
	{NVMM_DEVICE_MODULE_NAME,
	 0,
	 std_ops},

	nvmm_init_device,
	nvmm_uninit_device,
	NULL, // remove,

	nvmm_open,
	nvmm_close,
	nvmm_free,
	nvmm_read,
	nvmm_write,
	NULL,//nvmm_io,
	nvmm_ioctl,

	NULL, // select
	NULL, // deselect
};

struct driver_module_info sNvmmDriver = {
	{NVMM_DRIVER_MODULE_NAME,
	 0,
	 std_ops},

	nvmm_supports_device,
	nvmm_register_device,
	nvmm_init_driver,
	nvmm_uninit_driver,
	nvmm_register_child_devices,
	NULL, // rescan
	NULL, // removed
};

module_info *modules[] = {
	(module_info *)&sNvmmDriver,
	(module_info *)&sNvmmDevice,
	NULL};
*/
//	#pragma mark -

#define DEVICE_NAME "nvmm"

int32 api_version = B_CUR_DRIVER_API_VERSION;

status_t
init_hardware(void)
{
	return B_OK;
}


const char **
publish_devices(void)
{
	static const char *devices[] = {
		DEVICE_NAME, 
		NULL
	};

	return devices;
}


device_hooks *
find_device(const char *name)
{
	static device_hooks hooks = {
		&nvmm_open,
		&nvmm_close,
		&nvmm_free,
		&nvmm_ioctl,
		&nvmm_read,
		&nvmm_write,
		/* Leave select/deselect/readv/writev undefined. The kernel will
		 * use its own default implementation. The basic hooks above this
		 * line MUST be defined, however. */
		NULL,
		NULL,
		NULL,
		NULL
	};

	if (!strcmp(name, DEVICE_NAME))
		return &hooks;

	return NULL;
}


status_t
init_driver(void)
{
	return B_OK;
}


void
uninit_driver(void)
{
}
