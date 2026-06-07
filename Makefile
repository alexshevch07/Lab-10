# Цели:
#   shared  - собрать только разделяемую библиотеку
#   syntax  - проверить синтаксис исходников
#   analyze - статический анализ
#   clean   - удалить все артефакты сборки

CC          := gcc
CFLAGS      := -std=c99 -Wall -Wextra -Wpedantic
LDFLAGS     :=

# Каталоги
SRC_DIR     := src
INC_DIR     := include
BUILD_DIR   := build
REPORTS_DIR := reports

# Исходники библиотеки
LIB_SRCS    := $(wildcard $(SRC_DIR)/*.c)
LIB_OBJS    := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(LIB_SRCS))

# Артефакты
LIB_SO      := $(BUILD_DIR)/libstudent_table.so

.PHONY: shared
shared: $(LIB_SO)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(REPORTS_DIR):
	mkdir -p $(REPORTS_DIR)

# Объектные файлы библиотеки
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -fPIC -I$(INC_DIR) -c $< -o $@

$(LIB_SO): $(LIB_OBJS)
	$(CC) -shared -o $@ $^

.PHONY: syntax
syntax:
	@echo "Проверка синтаксиса"
	$(CC) $(CFLAGS) -I$(INC_DIR) -fsyntax-only $(LIB_SRCS)

.PHONY: analyze
analyze: $(REPORTS_DIR)
	@echo "gcc -fanalyzer"
	$(CC) $(CFLAGS) -fanalyzer -I$(INC_DIR) -c $(LIB_SRCS) -o /dev/null \
		2>&1 | tee $(REPORTS_DIR)/gcc_analyzer.txt || true
	@echo ""
	@echo "cppcheck"
	cppcheck --enable=all --inconclusive --std=c99 \
		--suppress=missingIncludeSystem \
        --suppress=duplicateCondition \
        --suppress=unusedFunction \
		-I$(INC_DIR) $(SRC_DIR) \
		2>&1 | tee $(REPORTS_DIR)/cppcheck.txt || true
	@echo ""
	@echo "Отчёты сохранены в $(REPORTS_DIR)/"

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR) $(REPORTS_DIR) docs
	@echo "Очистка завершена."
