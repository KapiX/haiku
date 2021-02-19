#ifndef NVMM_COMPAT_H
#define NVMM_COMPAT_H

#include <stdint.h>

#include <lock.h>
#include <SupportDefs.h>

#include <sys/param.h>
#include <sys/cdefs.h>

#define PAGE_SIZE B_PAGE_SIZE

#define MAXCPUS 64

/* __BIT(n): nth bit, where __BIT(0) == 0x1. */
#define	__BIT(__n) (((__n) == 32) ? 0 : ((uint32_t)1 << (__n)))

/* __BITS(m, n): bits m through n, m < n. */
#define	__BITS(__m, __n)	\
	((__BIT(MAX((__m), (__n)) + 1) - 1) ^ (__BIT(MIN((__m), (__n))) - 1))

/* Find least significant bit that is set */
#define	__LOWEST_SET_BIT(__mask) ((((__mask) - 1) & (__mask)) ^ (__mask))

#define	__SHIFTOUT(__x, __mask) (((__x) & (__mask)) / __LOWEST_SET_BIT(__mask))
#define	__SHIFTIN(__x, __mask) ((__x) * __LOWEST_SET_BIT(__mask))
#define	__SHIFTOUT_MASK(__mask) __SHIFTOUT((__mask), (__mask))

#define __CTASSERT(x)
#define CTASSERT(x)

#ifdef KDEBUG_LEVEL_2
#define KASSERT(cond) do {	\
	if (!(cond))				\
		panic ("%s failed", #cond);				\
} while (0)
#else
#define KASSERT(exp) do { \
} while (0)
#endif

#define __packed __attribute__((__packed__))
#define __aligned(x) __attribute__((__aligned__(x)))
#define __read_mostly
#define __diagused
#define __cacheline_aligned

#define __predict_true(exp)     __builtin_expect((exp), 1)
#define __predict_false(exp)    __builtin_expect((exp), 0)

#define _KERNEL 1

typedef mutex kmutex_t;

typedef phys_addr_t paddr_t;
typedef generic_addr_t vaddr_t;

static inline void
atomic_inc_uint(uint32_t* v)
{
	int32_t* vi = (int32_t*)(v);
	// TODO type mismatch
	atomic_add(vi, 1);
}

static inline void
atomic_dec_uint(uint32_t* v)
{
	int32_t* vi = (int32_t*)(v);
	// TODO type mismatch
	atomic_add(vi, -1);
}

#define time_second system_time()

typedef enum
{
	RW_READER = 0,
	RW_WRITER
} krw_t;

typedef struct {
	rw_lock* lock;
	krw_t op;
} krwlock_t;

static void
rw_init(krwlock_t* lock)
{
	rw_lock_init(lock->lock, "nvmm rw_lock");
}

static void
rw_destroy(krwlock_t* lock)
{
	rw_lock_destroy(lock->lock);	
}

static void
rw_enter(krwlock_t* lock, const krw_t op)
{
	lock->op = op;
	if(op == RW_READER) {
		rw_lock_read_lock(lock->lock);
	} else if(op == RW_WRITER) {
		rw_lock_write_lock(lock->lock);
	}
}

static void
rw_exit(krwlock_t* lock)
{
	if(lock->op == RW_READER) {
		rw_lock_read_unlock(lock->lock);
	} else if(lock->op == RW_WRITER) {
		rw_lock_write_unlock(lock->lock);
	}
}

static int
rw_write_held(krwlock_t* lock)
{
	return 0;
}

#define MUTEX_DEFAULT 0
#define IPL_NONE 0

static void
mutex_init_(mutex* mutex, int a, int b)
{
	mutex_init(mutex, "nvmm mutex");
}

static void
mutex_enter(mutex* mutex)
{
	mutex_lock(mutex);
}

static void
mutex_exit(mutex* mutex)
{
	mutex_unlock(mutex);
}

static int
mutex_owned(mutex* mutex)
{
	return 0;
}

typedef enum {
	KM_SLEEP = 0,
	KM_NOSLEEP
} km_flag_t;

void*
kmem_alloc(size_t size, km_flag_t kmflags);

void
kmem_free(void* p, size_t size);

struct uvm_object
{
	area_id area;
	void* address;
	int refs;
};

struct uvm_object *
uao_create(size_t size, int flags);

void
uao_detach(struct uvm_object *uobj);

void
uao_reference(struct uvm_object *uobj);

#define kernel_map 1

struct vm_map
{
	int area;
};

struct vmspace
{
	struct vm_map vm_map;
};

typedef unsigned int uvm_flag_t;

int uvm_map(struct vm_map *map, vaddr_t *startp, size_t size, struct uvm_object *uobj, off_t uoffset, size_t align, uvm_flag_t flags);
int uvm_map_pageable(struct vm_map *map, vaddr_t start, vaddr_t end, int new_pageable, int lockflags);
int uvm_unmap(struct vm_map *map, vaddr_t start, vaddr_t end);
int uvm_deallocate(struct vm_map *map, vaddr_t start, size_t size);

#endif
