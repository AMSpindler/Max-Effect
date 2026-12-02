################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/CMSIS_DSP/Source/arm_fir_f32.c \
../Drivers/CMSIS_DSP/Source/arm_fir_init_f32.c \
../Drivers/CMSIS_DSP/Source/arm_iir_lattice_f32.c \
../Drivers/CMSIS_DSP/Source/arm_iir_lattice_init_f32.c 

OBJS += \
./Drivers/CMSIS_DSP/Source/arm_fir_f32.o \
./Drivers/CMSIS_DSP/Source/arm_fir_init_f32.o \
./Drivers/CMSIS_DSP/Source/arm_iir_lattice_f32.o \
./Drivers/CMSIS_DSP/Source/arm_iir_lattice_init_f32.o 

C_DEPS += \
./Drivers/CMSIS_DSP/Source/arm_fir_f32.d \
./Drivers/CMSIS_DSP/Source/arm_fir_init_f32.d \
./Drivers/CMSIS_DSP/Source/arm_iir_lattice_f32.d \
./Drivers/CMSIS_DSP/Source/arm_iir_lattice_init_f32.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/CMSIS_DSP/Source/%.o Drivers/CMSIS_DSP/Source/%.su Drivers/CMSIS_DSP/Source/%.cyclo: ../Drivers/CMSIS_DSP/Source/%.c Drivers/CMSIS_DSP/Source/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/FFT-implementation-in-C-reduced" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/UI_headers" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/Audio_header" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/Include" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-CMSIS_DSP-2f-Source

clean-Drivers-2f-CMSIS_DSP-2f-Source:
	-$(RM) ./Drivers/CMSIS_DSP/Source/arm_fir_f32.cyclo ./Drivers/CMSIS_DSP/Source/arm_fir_f32.d ./Drivers/CMSIS_DSP/Source/arm_fir_f32.o ./Drivers/CMSIS_DSP/Source/arm_fir_f32.su ./Drivers/CMSIS_DSP/Source/arm_fir_init_f32.cyclo ./Drivers/CMSIS_DSP/Source/arm_fir_init_f32.d ./Drivers/CMSIS_DSP/Source/arm_fir_init_f32.o ./Drivers/CMSIS_DSP/Source/arm_fir_init_f32.su ./Drivers/CMSIS_DSP/Source/arm_iir_lattice_f32.cyclo ./Drivers/CMSIS_DSP/Source/arm_iir_lattice_f32.d ./Drivers/CMSIS_DSP/Source/arm_iir_lattice_f32.o ./Drivers/CMSIS_DSP/Source/arm_iir_lattice_f32.su ./Drivers/CMSIS_DSP/Source/arm_iir_lattice_init_f32.cyclo ./Drivers/CMSIS_DSP/Source/arm_iir_lattice_init_f32.d ./Drivers/CMSIS_DSP/Source/arm_iir_lattice_init_f32.o ./Drivers/CMSIS_DSP/Source/arm_iir_lattice_init_f32.su

.PHONY: clean-Drivers-2f-CMSIS_DSP-2f-Source

