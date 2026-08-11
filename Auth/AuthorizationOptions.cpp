#include "AuthorizationOptions.h"

AuthorizationOptions::AuthorizationOptions()
{
    allowedLogins["clientA"]={ 2096572082,2096572085};
    allowedLogins["clientB"]={2096572090};
    allowall.insert("admin");
}
