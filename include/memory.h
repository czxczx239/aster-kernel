#ifndef ASTER_MEMORY_H
#define ASTER_MEMORY_H

#include <types.h>
#include <multiboot.h>

/* ---- 物理页帧分配器 (bitmap) ---- */
void     pmm_init(multiboot_info_t *mbi);
void    *pmm_alloc_page(void);
void     pmm_free_page(void *page);
uint32_t pmm_free_page_count(void);

/* ---- 32 位分页 (identity map 0-8MB) ---- */
void paging_init(void);

/* ---- 内核堆 (bump allocator) ---- */
void    *kmalloc(uint32_t size);
void     kfree(void *ptr);
uint32_t kmalloc_used(void);

#endif
