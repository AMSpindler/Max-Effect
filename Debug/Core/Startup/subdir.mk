################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../Core/Startup/startup_stm32h7a3rgtx.s 

OBJS += \
./Core/Startup/startup_stm32h7a3rgtx.o 

S_DEPS += \
./Core/Startup/startup_stm32h7a3rgtx.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Startup/%.o: ../Core/Startup/%.s Core/Startup/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -g3 -DDEBUG -c -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7/Max_Effect_H7/Core/Src/lvgl-v9.6.0-lite -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-Core-2f-Startup

clean-Core-2f-Startup:
	-$(RM) ./Core/Startup/startup_stm32h7a3rgtx.d ./Core/Startup/startup_stm32h7a3rgtx.o

.PHONY: clean-Core-2f-Startup

