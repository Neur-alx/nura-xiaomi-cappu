// SPDX-License-Identifier: MIT
#define _GNU_SOURCE
#include <dlfcn.h>
#include <pthread.h>
#include <stddef.h>

static int (*real_pthread_create)(pthread_t *, const pthread_attr_t *,
				  void *(*)(void *), void *);

static const size_t MIN_STACK = 1024 * 1024; /* 1 MiB */

int pthread_create(pthread_t *thread, const pthread_attr_t *attr,
		   void *(*start_routine)(void *), void *arg)
{
	if (!real_pthread_create)
		real_pthread_create = dlsym(RTLD_NEXT, "pthread_create");

	if (!attr) {
		pthread_attr_t a;
		pthread_attr_init(&a);
		pthread_attr_setstacksize(&a, MIN_STACK);
		int r = real_pthread_create(thread, &a, start_routine, arg);
		pthread_attr_destroy(&a);
		return r;
	}

	size_t sz = 0;
	void *addr = NULL;
	if (pthread_attr_getstack(attr, &addr, &sz) == 0 && addr == NULL) {
		size_t cur = 0;
		pthread_attr_getstacksize(attr, &cur);
		if (cur < MIN_STACK) {
			pthread_attr_t a = *attr;
			pthread_attr_setstacksize(&a, MIN_STACK);
			return real_pthread_create(thread, &a, start_routine, arg);
		}
	}

	return real_pthread_create(thread, attr, start_routine, arg);
}
