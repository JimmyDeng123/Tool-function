#ifndef FCONTEXT_H
#define FCONTEXT_H

#ifdef __cplusplus
extern "C" {
#endif


extern void* make_fcontext(void *, size_t, void (*)());
extern void  jump_fcontext(void **, void *);



#ifdef __cplusplus
}
#endif

#endif // FCONTEXT_H