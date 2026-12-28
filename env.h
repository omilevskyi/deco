extern char **EnvVector;

void EnvInit(char **env);
char *EnvGet(const char *name);
void EnvPut(const char *name, const char *value);
void EnvDelete(const char *name);
