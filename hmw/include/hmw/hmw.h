#ifndef HMW__H_
#define HMW__H_

#ifdef __cplusplus
extern "C"
{
#endif

struct hmw_ds {
    int _a;
    int _b;
};

// APIs
void hmw_1(void);
int hmw_2(int);
void hmw_3(struct hmw_ds *);
void hmw_4(int, int);

#ifdef __cplusplus
}
#endif

#endif  // HMW__H_