################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_commands.c \
../Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_supplemental.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_commands.o \
./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_supplemental.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_commands.d \
./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_supplemental.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/%.o Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/%.su Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/%.c Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-libs-2f-FT800-2d-FT813

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-libs-2f-FT800-2d-FT813:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_commands.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_commands.d ./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_commands.o ./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_commands.su ./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_supplemental.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_supplemental.d ./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_supplemental.o ./Core/Src/lvgl-v9.6.0-lite/src/libs/FT800-FT813/EVE_supplemental.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-libs-2f-FT800-2d-FT813

