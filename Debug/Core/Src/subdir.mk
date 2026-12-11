################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/battery.c \
../Core/Src/encoder.c \
../Core/Src/factory_presets.c \
../Core/Src/filters.c \
../Core/Src/lcd.c \
../Core/Src/main.c \
../Core/Src/pedal_effect.c \
../Core/Src/preset_storage.c \
../Core/Src/stm32h7xx_hal_msp.c \
../Core/Src/stm32h7xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32h7xx.c \
../Core/Src/tlv320aic3204.c \
../Core/Src/tuner.c \
../Core/Src/ui.c \
../Core/Src/ui_battery.c \
../Core/Src/ui_effects.c \
../Core/Src/ui_img_splash_cat.c \
../Core/Src/ui_play.c \
../Core/Src/ui_presets.c \
../Core/Src/ui_theme.c \
../Core/Src/ui_toast.c \
../Core/Src/ui_tuner.c \
../Core/Src/whammy.c 

OBJS += \
./Core/Src/battery.o \
./Core/Src/encoder.o \
./Core/Src/factory_presets.o \
./Core/Src/filters.o \
./Core/Src/lcd.o \
./Core/Src/main.o \
./Core/Src/pedal_effect.o \
./Core/Src/preset_storage.o \
./Core/Src/stm32h7xx_hal_msp.o \
./Core/Src/stm32h7xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32h7xx.o \
./Core/Src/tlv320aic3204.o \
./Core/Src/tuner.o \
./Core/Src/ui.o \
./Core/Src/ui_battery.o \
./Core/Src/ui_effects.o \
./Core/Src/ui_img_splash_cat.o \
./Core/Src/ui_play.o \
./Core/Src/ui_presets.o \
./Core/Src/ui_theme.o \
./Core/Src/ui_toast.o \
./Core/Src/ui_tuner.o \
./Core/Src/whammy.o 

C_DEPS += \
./Core/Src/battery.d \
./Core/Src/encoder.d \
./Core/Src/factory_presets.d \
./Core/Src/filters.d \
./Core/Src/lcd.d \
./Core/Src/main.d \
./Core/Src/pedal_effect.d \
./Core/Src/preset_storage.d \
./Core/Src/stm32h7xx_hal_msp.d \
./Core/Src/stm32h7xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32h7xx.d \
./Core/Src/tlv320aic3204.d \
./Core/Src/tuner.d \
./Core/Src/ui.d \
./Core/Src/ui_battery.d \
./Core/Src/ui_effects.d \
./Core/Src/ui_img_splash_cat.d \
./Core/Src/ui_play.d \
./Core/Src/ui_presets.d \
./Core/Src/ui_theme.d \
./Core/Src/ui_toast.d \
./Core/Src/ui_tuner.d \
./Core/Src/whammy.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/battery.cyclo ./Core/Src/battery.d ./Core/Src/battery.o ./Core/Src/battery.su ./Core/Src/encoder.cyclo ./Core/Src/encoder.d ./Core/Src/encoder.o ./Core/Src/encoder.su ./Core/Src/factory_presets.cyclo ./Core/Src/factory_presets.d ./Core/Src/factory_presets.o ./Core/Src/factory_presets.su ./Core/Src/filters.cyclo ./Core/Src/filters.d ./Core/Src/filters.o ./Core/Src/filters.su ./Core/Src/lcd.cyclo ./Core/Src/lcd.d ./Core/Src/lcd.o ./Core/Src/lcd.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/pedal_effect.cyclo ./Core/Src/pedal_effect.d ./Core/Src/pedal_effect.o ./Core/Src/pedal_effect.su ./Core/Src/preset_storage.cyclo ./Core/Src/preset_storage.d ./Core/Src/preset_storage.o ./Core/Src/preset_storage.su ./Core/Src/stm32h7xx_hal_msp.cyclo ./Core/Src/stm32h7xx_hal_msp.d ./Core/Src/stm32h7xx_hal_msp.o ./Core/Src/stm32h7xx_hal_msp.su ./Core/Src/stm32h7xx_it.cyclo ./Core/Src/stm32h7xx_it.d ./Core/Src/stm32h7xx_it.o ./Core/Src/stm32h7xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32h7xx.cyclo ./Core/Src/system_stm32h7xx.d ./Core/Src/system_stm32h7xx.o ./Core/Src/system_stm32h7xx.su ./Core/Src/tlv320aic3204.cyclo ./Core/Src/tlv320aic3204.d ./Core/Src/tlv320aic3204.o ./Core/Src/tlv320aic3204.su ./Core/Src/tuner.cyclo ./Core/Src/tuner.d ./Core/Src/tuner.o ./Core/Src/tuner.su ./Core/Src/ui.cyclo ./Core/Src/ui.d ./Core/Src/ui.o ./Core/Src/ui.su ./Core/Src/ui_battery.cyclo ./Core/Src/ui_battery.d ./Core/Src/ui_battery.o ./Core/Src/ui_battery.su ./Core/Src/ui_effects.cyclo ./Core/Src/ui_effects.d ./Core/Src/ui_effects.o ./Core/Src/ui_effects.su ./Core/Src/ui_img_splash_cat.cyclo ./Core/Src/ui_img_splash_cat.d ./Core/Src/ui_img_splash_cat.o ./Core/Src/ui_img_splash_cat.su ./Core/Src/ui_play.cyclo ./Core/Src/ui_play.d ./Core/Src/ui_play.o ./Core/Src/ui_play.su ./Core/Src/ui_presets.cyclo ./Core/Src/ui_presets.d ./Core/Src/ui_presets.o ./Core/Src/ui_presets.su ./Core/Src/ui_theme.cyclo ./Core/Src/ui_theme.d ./Core/Src/ui_theme.o ./Core/Src/ui_theme.su ./Core/Src/ui_toast.cyclo ./Core/Src/ui_toast.d ./Core/Src/ui_toast.o ./Core/Src/ui_toast.su ./Core/Src/ui_tuner.cyclo ./Core/Src/ui_tuner.d ./Core/Src/ui_tuner.o ./Core/Src/ui_tuner.su ./Core/Src/whammy.cyclo ./Core/Src/whammy.d ./Core/Src/whammy.o ./Core/Src/whammy.su

.PHONY: clean-Core-2f-Src

