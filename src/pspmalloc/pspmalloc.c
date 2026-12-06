#include <pspuser.h>
#include <pspsysmem.h>
#include <stdint.h>

#define DEFAULT_VPL_SIZE (16 * 1024)
#define MAX_VPL_ALLOC_SIZE 512

extern void *memset(void * buffer_, int value, unsigned int size);

static SceUID mainVpl = -1;
static u8 useVpl = 1;

void pspmalloc_init(int use_vpl){
    useVpl = use_vpl;
}

/* I think we don't strictly need this but may as well leave it */
void memdestroy()
{
    if ( mainVpl < 0 ) return; /* No VPL to destroy */
    
    sceKernelDeleteVpl(mainVpl);
    mainVpl = -1;
}

SceUID memcreate(SceSize vplSize)
{
    if ( mainVpl >= 0 ) return mainVpl; // prevent creating a new vpl, there might be allocated buffers

    mainVpl = sceKernelCreateVpl("pspmalloc_vpl", PSP_MEMORY_PARTITION_USER, 0, vplSize, NULL);
    return mainVpl;
}

void *malloc(size_t size)
{
    if ( size == 0 ) return NULL;

    /* mainVpl not created by the user, we'll need to create our own instead */
    if ( mainVpl < 0 && useVpl)
    {
        memcreate(DEFAULT_VPL_SIZE); /* 16 KB for now */
    }

    uintptr_t *ptr = NULL;
    SceUID uid = mainVpl;

    /* We actually need to allocate an extra ptr to store the ptr */
    size_t total_size = size + sizeof(uintptr_t)*2;
    if ( !useVpl || size > MAX_VPL_ALLOC_SIZE || sceKernelTryAllocateVpl(mainVpl, total_size, (void **)&ptr) < 0 ) {
        uid = sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER, "", PSP_SMEM_High, total_size, NULL);
        if ( uid < 0 ) return NULL; /* No mem! */
        ptr = sceKernelGetBlockHeadAddr(uid);
    }
    ptr[0] = uid;
    ptr[1] = (uintptr_t)ptr; /* Save pointer in the first 4 bytes */

    return &ptr[2]; /* Return 2nd 4 bytes */
}

void *memalign(unsigned int align, size_t size)
{
    if ( size == 0 || (align & (align - 1)) ) return NULL;

    /* mainVpl not created by the user, we'll need to create our own instead */
    if ( mainVpl < 0 && useVpl)
    {
        memcreate(DEFAULT_VPL_SIZE); /* 16 KB for now */
    }

    const uintptr_t *ptr = NULL;
    SceUID uid = mainVpl;

    /* We need to allocate size + alignment + extra ptr because that's what it needs in the worst case scenario */
    size_t total_size = size + align + sizeof(uintptr_t)*2;
    if ( !useVpl || size > MAX_VPL_ALLOC_SIZE || sceKernelTryAllocateVpl(mainVpl, total_size, (void **)&ptr) < 0 ) {
        uid = sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER, "", PSP_SMEM_High, total_size, NULL);
        if ( uid < 0 ) return NULL; /* No mem! */
        ptr = sceKernelGetBlockHeadAddr(uid);
    }

    /* Get next aligned byte */
    uintptr_t *aligned = (uintptr_t*)(((uintptr_t)ptr + align + sizeof(uintptr_t)*2 - 1) & ~(align - 1));
    aligned[-1] = (uintptr_t)ptr; /* Save pointer in the first 4 aligned bytes */
    aligned[-2] = uid; /* Save Sce ID */

    return aligned; /* Return 2nd aligned 4 bytes */
}

void free(void* ptr)
{
    if (!ptr) return; /* invalid ptr */

    SceUID uid = ((uintptr_t *)ptr)[-2]; /* Get saved Sce ID */
    void *original = (void *)((uintptr_t *)ptr)[-1]; /* Get saved pointer from previous 4 bytes */
    if (useVpl && uid == mainVpl)
        sceKernelFreeVpl(mainVpl, original);
    else {
        sceKernelFreePartitionMemory(uid);
    }
}

void *calloc(size_t n, size_t size)
{
    if ( size == 0 || n > SIZE_MAX / size ) return NULL; /* Invalid size / Overflow check */

	size_t total = n * size;

	void *p = malloc(total);
	if ( !p ) return NULL;
	
	return memset(p, 0, total);
}