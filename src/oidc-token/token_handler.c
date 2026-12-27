#include "token_handler.h"

#include <stdlib.h>

#include "defines/ipc_values.h"
#include "ipc/cryptCommunicator.h"
#include "utils/file_io/oidc_file_io.h"
#include "utils/json.h"
#include "utils/key_value.h"
#include "utils/oidc_error.h"
#include "utils/printer.h"

void token_handleIdToken(const unsigned char useIssuerInsteadOfShortname,
                         const char*         name) {
  unsigned char remote   = useIssuerInsteadOfShortname ? 0
                           : oidcFileDoesExistCaseSensitive(name) ? 0
                                                       : 1;
  char*         response = ipc_cryptCommunicate(remote,
                                        useIssuerInsteadOfShortname
                                                    ? REQUEST_IDTOKEN_ISSUER
                                                    : REQUEST_IDTOKEN_ACCOUNT,
                                                name, "oidc-token");
  if (response == NULL) {
    if (remote && oidc_errno == OIDC_EENVVAR) {
      // Not configured locally and there is no remote agent to ask
      printAccountNotFoundError(name);
    } else {
      oidc_perror();
    }
    exit(EXIT_FAILURE);
  }
  INIT_KEY_VALUE(/* IPC_KEY_STATUS, */ OIDC_KEY_ERROR, OIDC_KEY_IDTOKEN);
  if (CALL_GETJSONVALUES(response) < 0) {
    printError("%s:%d Read malformed data. Please hand in bug report.\n",
               __FILE__, __LINE__);
    secFree(response);
    SEC_FREE_KEY_VALUES();
    exit(EXIT_FAILURE);
  }
  secFree(response);
  KEY_VALUE_VARS(/* status,  */ error, id_token);
  if (_error) {  // error
    if (errorMessageIsForError(_error, OIDC_ENOACCOUNT)) {
      printAccountNotFoundError(name);
    } else {
      printError("%s\n", _error);
    }
    SEC_FREE_KEY_VALUES();
    exit(EXIT_FAILURE);
  }
  printStdout("%s\n", _id_token);
  SEC_FREE_KEY_VALUES();
}
