DIRS := 01_split_dasar 02_include_guard 03_namespace 04_static 05_struct_module 06_project

all:
	@for d in $(DIRS); do $(MAKE) -C $$d; done

clean:
	@for d in $(DIRS); do $(MAKE) -C $$d clean; done

.PHONY: all clean
