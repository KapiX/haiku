

extern "C" {
#include "compat.h"
}

#include <kernel/vm/vm.h>

void*
kmem_alloc(size_t size, km_flag_t kmflags)
{
	size = ROUNDUP(size, B_PAGE_SIZE);

	virtual_address_restrictions virtualRestrictions = {};

	physical_address_restrictions physicalRestrictions = {};
	
    uint32 flags = kmflags == KM_SLEEP ? 0 : CREATE_AREA_DONT_WAIT;

    void* address;
    area_id area = create_area_etc(B_SYSTEM_TEAM, "nvmm physical buffer",
        size, B_FULL_LOCK, B_KERNEL_READ_AREA | B_KERNEL_WRITE_AREA,
        flags, 0, &virtualRestrictions, &physicalRestrictions, &address);
    if(area < 0)
        return NULL;
    
    return address;
}


void
kmem_free(void* p, size_t size)
{
    // XXX we don't need to care about size for nvmm
    delete_area(area_for(p));
}


struct uvm_object *
uao_create(size_t size, int flags)
{
    return NULL;
}

void
uao_detach(struct uvm_object *uobj)
{

}

void
uao_reference(struct uvm_object *uobj)
{

}