#pragma once
#include <algorithm>
#include <functional>
#include <utility>
#include <qobject.h>
#include <qpointer.h>
#include <wayland-client-core.h>
#include "qwayland-lumen-toplevel-identity-v1.h"

namespace qs::wayland::toplevel::wlr {
// Generated QtWayland wrappers do not retire proxies on destructor events.
// This helper owns exactly one raw proxy, independently of its QObject owner.
class IdentityReply: public QObject, public QtWayland::lumen_toplevel_identity_reply_v1 {
public:
	using Complete = std::function<void(IdentityReply*, quint64, const QString&)>;
	IdentityReply(QObject* owner, quint64 generation,
	    ::lumen_toplevel_identity_reply_v1* proxy, Complete complete)
	    : QObject(owner), owner(owner), generation(generation), proxy(proxy), complete(std::move(complete)) {
		this->init(proxy);
	}
	~IdentityReply() override { this->retire(); }
private:
	void retire() {
		if (auto* proxy = std::exchange(this->proxy, nullptr)) {
			wl_proxy_destroy(reinterpret_cast<wl_proxy*>(proxy));
		}
	}
	void lumen_toplevel_identity_reply_v1_result(uint32_t status, const QString& identifier) override {
		QPointer<IdentityReply> self(this);
		auto owner = std::exchange(this->owner, nullptr);
		const auto generation = this->generation;
		auto complete = std::move(this->complete);
		this->retire();
		if (owner) {
			QObject::disconnect(owner, nullptr, this, nullptr);
			const bool valid = status == 1 && !identifier.isEmpty() && identifier.size() <= 32
			    && std::all_of(identifier.cbegin(), identifier.cend(), [](QChar c) {
				    return c.unicode() >= 0x21 && c.unicode() <= 0x7e;
			    });
			complete(this, generation, valid ? identifier : QString());
		}
		// Completion may synchronously destroy the owner and this child.
		if (self) self->deleteLater();
	}
	QPointer<QObject> owner;
	quint64 generation;
	::lumen_toplevel_identity_reply_v1* proxy;
	Complete complete;
};
}
