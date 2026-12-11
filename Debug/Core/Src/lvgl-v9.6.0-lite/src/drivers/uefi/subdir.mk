################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_context.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_display.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_keyboard.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_pointer.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_touch.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_private.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_context.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_display.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_keyboard.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_pointer.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_touch.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_private.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_context.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_display.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_keyboard.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_pointer.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_touch.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_private.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/%.o Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/%.su Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/%.c Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-uefi

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-uefi:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_context.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_context.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_context.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_context.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_display.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_display.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_display.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_display.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_keyboard.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_keyboard.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_keyboard.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_keyboard.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_pointer.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_pointer.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_pointer.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_pointer.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_touch.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_touch.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_touch.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_indev_touch.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_private.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_private.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_private.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/uefi/lv_uefi_private.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-uefi

