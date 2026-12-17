/* GNU ld --wrap fault injection for startup-only pthread calls. */
#include <assert.h>
#include <errno.h>
#include <pthread.h>
#include <stdlib.h>

static int initialized;
static int calls;

int __real_pthread_mutex_init(pthread_mutex_t *, const pthread_mutexattr_t *);
int __real_pthread_mutex_destroy(pthread_mutex_t *);
int __real_pthread_create(pthread_t *, const pthread_attr_t *,
		void *(*)(void *), void *);

static void check_cleanup(void)
{
	assert(initialized == 0);
}

int __wrap_pthread_mutex_init(pthread_mutex_t *mutex,
	const pthread_mutexattr_t *attr)
{
	const char *fail_on = getenv("FAIL_MUTEX");
	int result;

	if (calls++ == 0)
		assert(atexit(check_cleanup) == 0);
	if (fail_on && calls == atoi(fail_on))
		return (EAGAIN);
	result = __real_pthread_mutex_init(mutex, attr);
	if (result == 0)
		initialized++;
	return (result);
}

int __wrap_pthread_mutex_destroy(pthread_mutex_t *mutex)
{
	int result = __real_pthread_mutex_destroy(mutex);

	if (result == 0)
		initialized--;
	return (result);
}

int __wrap_pthread_create(pthread_t *thread, const pthread_attr_t *attr,
	void *(*start)(void *), void *arg)
{
	if (getenv("FAIL_CREATE"))
		return (EAGAIN);
	return (__real_pthread_create(thread, attr, start, arg));
}

int __wrap_pthread_join(pthread_t thread, void **value)
{
	(void)thread;
	(void)value;
	/* Each injected case fails before creating even one thread. */
	abort();
}
