# A closed plugin is written exactly like an open one: the same iwp_add_plugin() from IWP.
iwp_add_plugin(iwp_hello
    SOURCES
        helloplugin.h
        helloplugin.cpp
        hellosession.h
        hellosession.cpp)
