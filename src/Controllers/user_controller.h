#pragma once

#include "../main.h"

void User_Create(http_s *h);
void User_ReadAll(http_s *h);
void User_ReadById(http_s *h);
void User_Update(http_s *h);
void User_Delete(http_s *h);
void User_Login(http_s *h);