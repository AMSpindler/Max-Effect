################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/naive_dft.c \
../Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/optimized_dft.c 

OBJS += \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/naive_dft.o \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/optimized_dft.o 

C_DEPS += \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/naive_dft.d \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/optimized_dft.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/%.o Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/%.su Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/%.cyclo: ../Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/%.c Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Inc-2f-FFT-2d-implementation-2d-in-2d-C-2d-reduced-2f-algorithms-2f-dft

clean-Core-2f-Inc-2f-FFT-2d-implementation-2d-in-2d-C-2d-reduced-2f-algorithms-2f-dft:
	-$(RM) ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/naive_dft.cyclo ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/naive_dft.d ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/naive_dft.o ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/naive_dft.su ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/optimized_dft.cyclo ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/optimized_dft.d ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/optimized_dft.o ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/dft/optimized_dft.su

.PHONY: clean-Core-2f-Inc-2f-FFT-2d-implementation-2d-in-2d-C-2d-reduced-2f-algorithms-2f-dft

