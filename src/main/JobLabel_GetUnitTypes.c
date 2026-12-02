#include "unit_data.h"

JobLabelUnitTypes *JobLabel_GetUnitTypes(s32 jobLabelId)
{
    JobLabelUnitTypes *jobLabelTable = SystemData_GetTable(SYSTEM_DATA_JOB_LABEL);
    if (jobLabelTable == 0) {
        return 0;
    }
    if (jobLabelId < 0) {
        jobLabelId = 0;
    } else if (jobLabelId > 57) {
        jobLabelId = 57;
    }
    return &jobLabelTable[jobLabelId];
}
