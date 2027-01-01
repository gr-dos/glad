/* Stands in for Ethan Brodsky's SMIX, which is not GPL: no sound. Written
   from the calls sound.cpp makes. */
typedef struct { signed char *soundptr; unsigned long soundsize; } SOUND;
inline int init_sb(int, int, int, int) { return 0; }
inline void shutdown_sb() {}
inline void init_mixing() {}
inline void shutdown_mixing() {}
inline void load_sound(SOUND **, char *) {}
inline void free_sound(SOUND **) {}
inline void start_sound(SOUND *, int, unsigned char, int) {}
inline void set_sound_volume(unsigned char) {}
