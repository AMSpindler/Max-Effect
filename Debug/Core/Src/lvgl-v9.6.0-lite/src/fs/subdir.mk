################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs.c \
../Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_fatfs.c \
../Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_frogfs.c \
../Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_littlefs.c \
../Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_memfs.c \
../Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_posix.c \
../Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_stdio.c \
../Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_uefi.c \
../Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_win32.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs.o \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_fatfs.o \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_frogfs.o \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_littlefs.o \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_memfs.o \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_posix.o \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_stdio.o \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_uefi.o \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_win32.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs.d \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_fatfs.d \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_frogfs.d \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_littlefs.d \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_memfs.d \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_posix.d \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_stdio.d \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_uefi.d \
./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_win32.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/fs/%.o Core/Src/lvgl-v9.6.0-lite/src/fs/%.su Core/Src/lvgl-v9.6.0-lite/src/fs/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/fs/%.c Core/Src/lvgl-v9.6.0-lite/src/fs/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/FFT-implementation-in-C-reduced" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/UI_headers" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/Audio_header" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/Include" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-fs

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-fs:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs.d ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs.o ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs.su ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_fatfs.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_fatfs.d ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_fatfs.o ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_fatfs.su ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_frogfs.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_frogfs.d ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_frogfs.o ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_frogfs.su ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_littlefs.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_littlefs.d ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_littlefs.o ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_littlefs.su ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_memfs.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_memfs.d ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_memfs.o ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_memfs.su ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_posix.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_posix.d ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_posix.o ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_posix.su ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_stdio.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_stdio.d ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_stdio.o ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_stdio.su ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_uefi.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_uefi.d ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_uefi.o ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_uefi.su ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_win32.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_win32.d ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_win32.o ./Core/Src/lvgl-v9.6.0-lite/src/fs/lv_fs_win32.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-fs

