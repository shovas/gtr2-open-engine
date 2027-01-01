/* SPDX-License-Identifier: MPL-2.0 */
#include "rfm.h"
int prototype_match(const char *filter,const char *properties) {
    int out=0;
    return rfm_filter_match_checked(filter,properties,&out)==RFM_MATCH_OK ? out : -1;
}
