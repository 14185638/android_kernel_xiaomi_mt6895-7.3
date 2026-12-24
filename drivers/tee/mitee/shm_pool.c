/*
 * Copyright (c) 2015, Linaro Limited
 * Copyright (c) 2017, EPAM Systems
 * Copyright (C) 2021 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */
#include <linux/device.h>
#include <linux/dma-buf.h>
#include <linux/genalloc.h>
#include <linux/slab.h>
#include <linux/tee_core.h>
#include "optee_private.h"
#include "optee_smc.h"
#include "shm_pool.h"

static int mitee_pool_alloc(struct tee_shm_pool *pool,
			    struct tee_shm *shm, size_t size, size_t align)
{
	if (shm->flags & TEE_SHM_PRIV)
		return tee_dyn_shm_alloc_helper(shm, size, align, NULL);

	return tee_dyn_shm_alloc_helper(shm, size, align, optee_shm_register);
}

static void mitee_pool_free(struct tee_shm_pool *pool,
			    struct tee_shm *shm)
{
	if (shm->flags & TEE_SHM_PRIV)
		tee_dyn_shm_free_helper(shm, NULL);
	else
		tee_dyn_shm_free_helper(shm, optee_shm_unregister);
}

static void mitee_pool_destroy(struct tee_shm_pool *pool)
{
	kfree(pool);
}

static const struct tee_shm_pool_ops mitee_pool_ops = {
	.alloc = mitee_pool_alloc,
	.free = mitee_pool_free,
	.destroy_pool = mitee_pool_destroy,
};

struct tee_shm_pool *optee_shm_pool_alloc_pages(void)
{
	struct tee_shm_pool *pool = kzalloc(sizeof(*pool), GFP_KERNEL);

	if (!pool)
		return ERR_PTR(-ENOMEM);

	pool->ops = &mitee_pool_ops;
	return pool;
}
