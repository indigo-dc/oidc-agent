#ifndef OIDC_FILE_IO_H
#define OIDC_FILE_IO_H

#include "utils/oidc_error.h"
#include "wrapper/list.h"

char*        getOidcDir();
oidc_error_t createOidcDir();
oidc_error_t writeOidcFile(const char* filename, const char* text);
oidc_error_t appendOidcFile(const char* filename, const char* text);
char*        readOidcFile(const char* filename, unsigned char log_error);
int          oidcFileDoesExist(const char* filename);
int          oidcFileDoesExistCaseSensitive(const char* filename);
void         printAccountNotFoundError(const char* shortname);
int          removeOidcFile(const char* filename);
char*        concatToOidcDir(const char* filename);
list_t*      getLinesFromOidcFile(const char* filename);
list_t*      getLinesFromOidcFileWithoutComments(const char* filename);
char*        getFileContentFromOidcFileAfterLine(const char*   path,
                                                 const char*   lineContentPrefix,
                                                 long          startChar,
                                                 unsigned char allIfLineNotFound);

#endif  // OIDC_FILE_IO_H
