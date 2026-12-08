/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

namespace Main {
class Account;
} // namespace Main

namespace Mg {

[[nodiscard]] bool IsHiddenAccount(not_null<Main::Account*> account);
[[nodiscard]] bool IsConcealedAccount(not_null<Main::Account*> account);
[[nodiscard]] bool IsListedAccount(
	not_null<Main::Account*> account,
	Main::Account *current);
[[nodiscard]] int ListedAccountsCount(Main::Account *current);
[[nodiscard]] int ListedAccountsCount();
[[nodiscard]] std::vector<not_null<Main::Account*>> ListedOrderedAccounts(
	Main::Account *current);
[[nodiscard]] std::vector<not_null<Main::Account*>> HiddenOrderedAccounts();
[[nodiscard]] rpl::producer<> HiddenAccountsChanges();

[[nodiscard]] bool HasHiddenAccountsCode();
[[nodiscard]] bool CheckHiddenAccountsCode(const QString &code);
void SetHiddenAccountsCode(const QString &code);

[[nodiscard]] bool HiddenAccountsUnlocked();
void UnlockHiddenAccounts();
void LockHiddenAccounts();

[[nodiscard]] bool HideHiddenAccountsOnLeave();
void SetHideHiddenAccountsOnLeave(bool hide);
void TurnOffHiddenAccounts();

[[nodiscard]] bool CanHideAccount(not_null<Main::Account*> account);
void SetAccountHidden(not_null<Main::Account*> account, bool hidden);

[[nodiscard]] Main::Account *VisibleAccountInstead(
	not_null<Main::Account*> account);
void ForgetHiddenAccount(uint64 sessionUniqueId);
void HiddenAccountsFileDialogShown(bool shown);
void SetupHiddenAccounts();

} // namespace Mg
