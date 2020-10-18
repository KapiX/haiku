/*
 * Copyright 2020, Haiku, Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Authors:
 *		Kacper Kasper <kacperkasper@gmail.com>
 */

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

static device_manager_info *sDeviceManager;

struct nvmm_driver_info
{
	device_node* node;
};

struct nvmm_impl;

static const struct nvmm_impl *nvmm_impl_list[] = {
#if defined(__x86_64__) && 0
	&nvmm_x86_svm,	/* x86 AMD SVM */
	&nvmm_x86_vmx	/* x86 Intel VMX */
#endif
};


//	#pragma mark - driver module API


static float
nvmm_supports_device(device_node* parent)
{
	CALLED();

	const char* bus = NULL;
	if (sDeviceManager->get_attr_string(parent, B_DEVICE_BUS, &bus, false)
			== B_OK
		&& strcmp(bus, "generic") == 0) {
		return 0.8f;
	}

	return 1.0f;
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


module_dependency module_dependencies[] = {
	{B_DEVICE_MANAGER_MODULE_NAME, (module_info **)&sDeviceManager},
	{}};

struct device_module_info sNvmmDevice = {
	{NVMM_DEVICE_MODULE_NAME,
	 0,
	 NULL},

	nvmm_init_device,
	nvmm_uninit_device,
	NULL, // remove,

	nvmm_open,
	nvmm_close,
	nvmm_free,
	nvmm_read,
	nvmm_write,
	nvmm_io,
	nvmm_ioctl,

	NULL, // select
	NULL, // deselect
};

struct driver_module_info sNvmmDriver = {
	{NVMM_DRIVER_MODULE_NAME,
	 0,
	 NULL},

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