#include <windows.h>

typedef struct _OBJECT_ATTRIBUTES {
    ULONG Length;                                                           //0x0
    VOID* RootDirectory;                                                    //0x8
    struct _UNICODE_STRING* ObjectName;                                     //0x10
    ULONG Attributes;                                                       //0x18
    VOID* SecurityDescriptor;                                               //0x20
    VOID* SecurityQualityOfService;                                       

}*POBJECT_ATTRIBUTES, OBJECT_ATTRIBUTES;


typedef struct _PS_ATTRIBUTE {
        ULONGLONG Attribute;                            /// PROC_THREAD_ATTRIBUTE_XXX | PROC_THREAD_ATTRIBUTE_XXX modifiers, see ProcThreadAttributeValue macro and Windows Internals 6 (372)
        SIZE_T Size;                                            /// Size of Value or *ValuePtr
        union {
                ULONG_PTR Value;                                /// Reserve 8 bytes for data (such as a Handle or a data pointer)
                PVOID ValuePtr;                                 /// data pointer
        };
        PSIZE_T ReturnLength;                           /// Either 0 or specifies size of data returned to caller via "ValuePtr"
} PS_ATTRIBUTE, *PPS_ATTRIBUTE_LIST;


typedef NTSTATUS(NTAPI* pNTCreateThreadEx)(
    _Out_    PHANDLE            ThreadHandle,
    _In_     ACCESS_MASK        DesiredAccess,
    _In_opt_ POBJECT_ATTRIBUTES ObjectAttributes,
    _In_     HANDLE             ProcessHandle,
    _In_     PVOID              StartRoutine,
    _In_opt_ PVOID              Argument,
    _In_     ULONG              CreateFlags,
    _In_     SIZE_T             ZeroBits,
    _In_     SIZE_T             StackSize,
    _In_     SIZE_T             MaximumStackSize,
    _In_opt_ PPS_ATTRIBUTE_LIST AttributeList);

