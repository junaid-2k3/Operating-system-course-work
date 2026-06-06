#include <pthread.h>
#include <stdio.h>

void *worker(void *arg)
{
    const char *name = (const char *)arg;
    printf("%s thread is running. Thread ID = %ld\n", name, pthread_self());
    return NULL;
}

int main(void)
{
    pthread_t joinable_thread;
    pthread_t detached_thread;
    pthread_attr_t attr;
    int rc;
    int joinable_rc;
    int detached_rc;

    rc = pthread_create(&joinable_thread, NULL, worker, "JOINABLE");
    printf("pthread_create JOINABLE returned: %d\n", rc);

    rc = pthread_attr_init(&attr);
    printf("pthread_attr_init returned: %d\n", rc);
    rc = pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    printf("pthread_attr_setdetachstate returned: %d\n", rc);
    rc = pthread_create(&detached_thread, &attr, worker, "DETACHED");
    printf("pthread_create DETACHED returned: %d\n", rc);
    rc = pthread_attr_destroy(&attr);
    printf("pthread_attr_destroy returned: %d\n", rc);

    joinable_rc = pthread_join(joinable_thread, NULL);
    detached_rc = pthread_join(detached_thread, NULL);

    printf("pthread_join on JOINABLE thread returned: %d (0 means success)\n", joinable_rc);
    printf("pthread_join on DETACHED thread returned: %d (non-zero means failure, expected)\n", detached_rc);

    return 0;
}
