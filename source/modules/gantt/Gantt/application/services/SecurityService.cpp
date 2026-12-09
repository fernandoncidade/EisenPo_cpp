// SPDX-License-Identifier: AGPL-3.0-only
#include "SecurityService.hpp"
#include <QByteArray>
#include <QRandomGenerator>
#include <algorithm>

namespace source::gantt {

SecurityService::SecurityService() = default;

QString SecurityService::issue_token(const QString &user_id, UserRole role, int validity_hours)
{
    QByteArray entropy(32, Qt::Uninitialized);
    auto *rng = QRandomGenerator::system();
    for (int i = 0; i < entropy.size(); i += 4) {
        const quint32 word = rng->generate();
        entropy[i] = static_cast<char>((word >> 24) & 0xFF);
        entropy[i + 1] = static_cast<char>((word >> 16) & 0xFF);
        entropy[i + 2] = static_cast<char>((word >> 8) & 0xFF);
        entropy[i + 3] = static_cast<char>(word & 0xFF);
    }
    const QString token = QString::fromLatin1(entropy.toHex());
    UserSession session;
    session.user_id = user_id;
    session.token = token;
    session.role = role;
    session.expires_at = QDateTime::currentDateTime().addSecs(validity_hours * 3600);

    active_tokens_.insert(token, session);
    return token;
}

bool SecurityService::validate_token(const QString &token, UserRole &out_role, QString &out_user_id) const
{
    if (token.isEmpty()) {
        return false;
    }

    auto it = active_tokens_.find(token);
    if (it == active_tokens_.end()) {
        return false;
    }

    if (QDateTime::currentDateTime() > it->expires_at) {
        return false;
    }

    out_role = it->role;
    out_user_id = it->user_id;
    return true;
}

bool SecurityService::can_view(UserRole role) const
{
    Q_UNUSED(role);
    return true; // All authenticated roles can view
}

bool SecurityService::can_edit(UserRole role) const
{
    return (role == UserRole::Admin || role == UserRole::Engineer);
}

bool SecurityService::can_manage_baselines(UserRole role) const
{
    return (role == UserRole::Admin || role == UserRole::Engineer);
}

bool SecurityService::can_administer(UserRole role) const
{
    return (role == UserRole::Admin);
}

bool SecurityService::check_rate_limit(const QString &client_identifier, int max_per_minute)
{
    QDateTime now = QDateTime::currentDateTime();
    RateBucket &bucket = rate_buckets_[client_identifier];

    if (!bucket.last_refill.isValid()) {
        bucket.tokens = max_per_minute;
        bucket.last_refill = now;
    } else {
        qint64 secs = bucket.last_refill.secsTo(now);
        if (secs > 0) {
            double refill = (static_cast<double>(secs) / 60.0) * max_per_minute;
            bucket.tokens = std::min(max_per_minute, bucket.tokens + static_cast<int>(refill));
            bucket.last_refill = now;
        }
    }

    if (bucket.tokens > 0) {
        bucket.tokens--;
        return true;
    }

    return false;
}

} // namespace source::gantt
